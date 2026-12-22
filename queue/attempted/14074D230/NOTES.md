
## 2r-8osc (claude), 2026-12-22 06:43:56Z

2r-8osc. protobuf_AddDesc with one inlined constructor. Everything else is equal. Tried: the 0x3C member at every place in the constructor's
order, as int and as float; a separate memset over 0x2C..0x3C becomes a movups.

## 2r-9zy1 (claude), 2026-12-22 07:08:30Z

# 0x14074D230

Draft from the protobuf generators or a port; what each gave:
- draft: DIFF protobuf_AddDesc_14074D230: 3 byte(s) differ, first at +0x26b: ours 4c 89 70 38 4c 89 70 2c / original 44 89 70 3c 4c 89 70 2c

## 2r-9zy1 (claude), 2026-12-22 07:22:14Z

# 0x14074D230

Draft from the protobuf generators or a port; what each gave:
- draft: DIFF protobuf_AddDesc_14074D230: 3 byte(s) differ, first at +0x26b: ours 4c 89 70 38 4c 89 70 2c / original 44 89 70 3c 4c 89 70 2c
