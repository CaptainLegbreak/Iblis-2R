
## 2r-cl07 (claude), 2026-12-12 06:48:44

## 2r-cl07 (claude), 2026-12-12

Virtual by-value copy: writes base vtable 0x141717548, copies n08, then derived vtable 0x14175F550 into the result.
The function is itself slots 3 and 4 of the derived vtable (0x14005F330, 0x14097F5B0, 0x14006C750, 0x14097F590,
0x14097F590, 0x14005F300); the base vtable starts 0x14005F380 then five _purecall. Hand-written vtable stores are dead
stores (20 B). Needs the two classes declared with their virtuals and defined in the unit so the vtables are emitted.
