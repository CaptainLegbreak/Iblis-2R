# 0x14105E670
EQUAL. Destructor body: restores the vtable, removes this object's delegate (object from the identity cast 0x1402DCFB0, call 0x14105F140) from the event at 0x141DCC178 under its spin lock, then frees the buffers at +0x38 and +0x28 and, when present, destroys the 0x18 item array (0x14105F3D0 over 0..count) and frees it. Event/guard/buffer helpers are copied from verified 0x1410150D0.
