
## 2r-8hy5 (claude), 2026-12-13 23:26:58

# 0x1415DBCB4
CRT-style cleanup in the last .text page: if the global object at 0x141D655E8 exists, call its virtual slot
0x10, and if that returns an object, call that object's slot 0 with 1 (deleting destructor). Both calls go through
the control-flow-guard dispatch (sub_00000001415DD268), which this build's flags do not produce.
