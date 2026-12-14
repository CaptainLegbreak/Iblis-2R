
## 2r-8hy5 (claude), 2026-12-14 11:15:21

# 0x140B9F730
Logic matches (raw-copy mode 3 consumes min(available, remaining), then calls sub_140B9F360 with 0x17 or 0;
other modes tail-jump to sub_140B9F400(this, stream, 2)). The original does not form the tail call to
sub_140B9F360 (keeps a frame and a dead `mov edx, eax` after it) and updates the fields in memory;
ours tail-jumps and keeps the values in registers.
Family: tail call not formed.
