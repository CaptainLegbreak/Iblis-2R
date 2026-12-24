# 0x140488BE0

std::copy over 0x78-byte records. The implicit operator= copies two ints, then a string member whose operator= is 'if (this != &o) 0x1400648B0(this, o.pText, o.nLength)', then three trailing fields. Matched first try.
