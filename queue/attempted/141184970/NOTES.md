
## 2r-8hy5 (claude), 2026-12-14 11:29:32

# 0x141184970
Protobuf serialize with three optional fields (1: sub_140713C40 on +0x18, 2: sub_140719C70 on the int at +0x28,
3: sub_140713C40 on +0x20), then unknown fields via the 0x140A6CCA0 tail call (template 14072D870).
Logic matches; the original carries the output pointer in r8 between the calls, ours in rdx.
Family: register allocation.
