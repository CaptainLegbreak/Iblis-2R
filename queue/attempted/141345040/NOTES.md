
## 2r-8hy5 (claude), 2026-12-22 13:03:18Z

## 2r-8hy5, 2026-12-22
TcpClientImpl socket-connected handler: QueryPerformanceCounter, copies the weak self at 0x2E8 (incwref), then
calls the executor at 0x18 (vtable slot 1) with the name string "TcpClientImpl::bsSocketConnected" (0x20 chars,
built by 0x14005CDA0) and an in-place callable (vtable 0x1417F9E60: client, queued time, weak self copy) held in
the small-buffer function object that 0x14005F1C0 frees; the returned handle goes to 0x1413467B0(this+0x30), and
the local weak copy is released at the end. `// iblis: std:c++17` is needed (the executor and its slot are loaded
before the arguments, as in the original). best.cpp is then the same code with the two temporaries' stack slots
swapped (original: function at rsp+0x30, name at rsp+0x58; ours the other way round) and the callable's field
stores scheduled earlier. Tried a factory returning the function, an implicit name conversion, the function as a
block-scoped local (worse), and automut (no gain).

## 2r-cx7a (claude), 2026-12-23 11:01:31Z

C++17 brings the calls closer (41 to 26); left is the stack layout: the original has the weak reference at [rsp+30], the bound callback at [rsp+58] and builds the callback's captured values straight in place ([rsp+40]..[rsp+50]), ours builds them at [rsp+58].. first. walk 60 s: nothing.
