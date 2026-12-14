
## 2r-8hy5 (claude), 2026-12-14 00:06:16

0x140B20340: looks up an object through 0x140B1BF20 into a local smart handle (released through 0x140B1DD10 on unwind, termination handler), then asks its +0x128 provider (slot 4) for an int or falls back to +0x144; -1 when missing. Needs the handle class with a destructor so the EH state matches; not attempted beyond the starter.
