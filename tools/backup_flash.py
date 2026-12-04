"""Read-only full-flash backup over USB-Serial/JTAG. usage: python tools/backup_flash.py PORT MAC OUT

On this watch some data patterns stall esptool's stub transfer; failing blocks are split
into smaller reads. Every read and the whole image are checked by MD5.
"""
import hashlib, os, sys, time
from esptool.cmds import detect_chip, attach_flash, run_stub

PORT, MAC, OUT = sys.argv[1:4]
SIZE, BLOCK = 0x2000000, 0x10000

def connect():
    esp = detect_chip(PORT)
    assert esp.CHIP_NAME == "ESP32-S3", esp.CHIP_NAME
    mac = ":".join("%02x" % b for b in esp.read_mac())
    assert mac == MAC.lower(), f"wrong device {mac}"
    esp = run_stub(esp); attach_flash(esp); esp.flash_set_parameters(SIZE)
    return esp

part = OUT + ".part"
done = os.path.getsize(part) // BLOCK * BLOCK if os.path.exists(part) else 0
f = open(part, "r+b" if done else "wb"); f.truncate(done); f.seek(done)
esp, fails, t0 = connect(), 0, time.time()
FF = hashlib.md5(b"\xff" * BLOCK).hexdigest()

def read(off, n):
    global esp, fails
    try:
        d = esp.read_flash(off, n); assert len(d) == n
        return d
    except Exception as e:
        fails += 1; print(f"split {off:#x}+{n:#x}: {e}", flush=True)
        if fails > 400 or n <= 16: sys.exit(f"cannot read {off:#x}+{n}")
        try: esp._port.close()
        except Exception: pass
        time.sleep(1); esp = connect()
        return read(off, n // 2) + read(off + n // 2, n // 2)

while done < SIZE:
    d = b"\xff" * BLOCK if esp.flash_md5sum(done, BLOCK) == FF else read(done, BLOCK)
    f.write(d); f.flush(); done += BLOCK
    if done % 0x200000 == 0: print(f"{done >> 20} MB {time.time()-t0:.0f}s", flush=True)
f.close()
data = open(part, "rb").read()
bad = 0
for o in range(0, SIZE, 0x400000):
    if esp.flash_md5sum(o, 0x400000) != hashlib.md5(data[o:o+0x400000]).hexdigest(): bad += 1; print(f"MD5 MISMATCH {o:#x}")
esp.hard_reset(); esp._port.close()
if bad: sys.exit(1)
os.replace(part, OUT)
print("VERIFIED", len(data), "retries", fails, "sha256", hashlib.sha256(data).hexdigest())
print("upper half equals lower half:", data[:SIZE//2] == data[SIZE//2:], "upper all FF:", data[SIZE//2:].count(0xFF) == SIZE//2)
