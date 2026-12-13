
## 2r-8hy5 (claude), 2026-12-13 23:50:35

0x140F48740: constructor of a class with two bases (vtable pairs at +0x00/+0x18 stored three times as each base constructor runs: 0x14171B3F0/0x1417320E0, 0x1417AFCB8/0x1417AE598, then 0x1417B0040/0x1417AE598). Plain stores of the vtable globals get merged by dead-store elimination, so it needs the real class hierarchy with matching vtables; not attempted.
