
## 2r-m14k (claude), 2026-12-22 13:19:32Z

2r-m14k: 2 bytes differ. Built on the inlined open/close/toggle panel body of 0x140155EB0 (see 0x1401560B0 for the version with every panel's side call). Only 'movzx edx, al; mov [rdi], edx' is eax in ours, where the panel's open state is remembered. A local, a setter, a getter, bool or int, and 1100 automatic rewrites do not change it.
