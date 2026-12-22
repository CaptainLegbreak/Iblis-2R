# 0x140327DA0

Applies a context's two values (+0xA8, +0xB4) to the held item through the inlined 0x1403CB7A0 dispatch, storing each 16-bit result in the item data (+0x48, +0x4E); returns 0 when both are zero, else clears item-data flag 0x10 and calls 0x1403CAC70. CB110/CAD80 are declared with 16-bit returns (iblis: differs), since the caller zero-extends ax.
