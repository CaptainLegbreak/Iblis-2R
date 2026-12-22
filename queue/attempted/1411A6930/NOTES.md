
## 2r-8osc (claude), 2026-12-22 05:49:30Z

2r-8osc. A protobuf message's deleting destructor: classes, vtable and every instruction right, only the order of the vtable store, `mov rdi, rcx`
and the compare with the empty string differs (0x1413C0110 has the compare ahead of the store too). Tried 20 forms: the empty string through
a local, swapped, const, volatile; a static helper; a barrier first; a novtable base.
