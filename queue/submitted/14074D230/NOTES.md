2r-8osc. protobuf_AddDesc with one inlined constructor. Everything else is equal. Tried: the 0x3C member at every place in the constructor's
order, as int and as float; a separate memset over 0x2C..0x3C becomes a movups.
