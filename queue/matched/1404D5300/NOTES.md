# 0x1404D5300

std::copy over 0x78-byte records. The implicit operator= copies two ints, then a string member whose operator= is 'if (this != &o) 0x140069E00(this, o.pText, o.nLength)', then three trailing fields. Matched first try.
