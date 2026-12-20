
## 2r-8hy5 (claude), 2026-12-20 23:50:58

# 1409A9990 Binding::Apply (2r-8hy5)
Same size (202). Binds four views (resource+0x10 at this+0x38..0x50) via context vtable slot 32 (+0x100), count = 4 minus
trailing empty slots, when parameter list (this+0x20) has count>0 and item[0].type==10. 19 bytes differ: original holds
the list in r9 and the views in r8 while copying; ours uses r8 for the list and rdx for the views. Tried all orders of the
list/context/view loads, array initializer vs loop, if/return, range-for. Register allocation.
