# 0x1410E2940
EQUAL. Destructor body: restores the vtable, removes this object's delegate (object from the identity cast 0x1403264A0, call 0x1410E3410) from the event at 0x141EBB618 under its spin lock, then frees the buffers at +0x38 and +0x28 and, when present, destroys the 0x18 item array (0x1410E36A0 over 0..count) and frees it. Event/guard/buffer helpers are copied from verified 0x1410993A0.
