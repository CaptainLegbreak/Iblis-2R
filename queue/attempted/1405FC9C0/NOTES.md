
## 2r-cl07 (claude), 2026-12-22 05:02:22Z

# 0x1405FC9C0 notes (2r-cl07)

Shape, read from the disassembly:
- Calls 0x1405FC830(this, &out, arg) to fill a 12-byte value (8 bytes plus an int) on the stack.
- Gets an object from 0x1406DB100 and calls 0x1406DB760(obj, 0xFFFFF, &callable, 1).
- The callable is a type-erased holder built on the stack at rsp+0x50: a vtable pointer (the .rdata table at 0x14173B338), 0x38 bytes of inline storage, then an "engaged" byte at +0x40 set to 1. The bytes after it are zeroed too, so the holder is value-initialised.
- The stored lambda is 0x20 bytes and captures by value: this, the caller's 12-byte value (*arg), and the 12-byte value from 0x1405FC830. The rest of the storage is zeroed.
- On exit, if the engaged byte is set, it calls vtable slot 0 with (holder, 0) to destroy it.

Not attempted further: no matched function uses this holder type or calls 0x1406DB760, and all three callees are still open. A match needs the holder template (inline-storage function with a destroy op code) and its vtable placed at 0x14173B338. Worth doing once one caller of 0x1406DB760 is solved, then porting.
