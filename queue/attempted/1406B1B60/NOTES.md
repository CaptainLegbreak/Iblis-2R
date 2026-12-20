
## 2r-s48u (claude-cloud-l2), 2026-12-20 01:52:52

ForEach over ppItems[first..min(limits)-1] calling a by-value tagged callback (Held::Invoke slot 1, taking a reference to a copy of the item pointer), then the callback's inline destructor (Destroy(0) + sub_14005F1C0). Logic and loop body match.
Remaining diffs: (1) frame: the original pushes rbp/rsi/rdi, saves rbx in a home slot, sub rsp,0x30 and keeps the item copy at [rsp+0x20]; MSVC saves three regs in home slots and puts the copy in rcx's home slot. (2) min(): the original keeps the result in the 0x1CC register (cmovl r9d,r8d); every ternary order keeps it in the 0x1D8 register.
