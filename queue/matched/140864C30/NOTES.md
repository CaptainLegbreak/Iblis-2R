# 0x140864C30 record copy assignment (391 B)

EQUAL. A defaulted operator= over {u64, 32-byte block, eight counted references}; each reference's operator= releases the old one through 0x1407DBB70 and adds one to the new count with `_InterlockedExchangeAdd(q, 1)`. The 32-byte block must be one member (xmm0 then xmm1), the references eight members (an array would loop).
