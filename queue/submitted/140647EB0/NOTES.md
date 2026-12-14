# 140647EB0 lessons
- Copy constructor of a 0x5C record with a counted reference at +0x50 (refcount at +0xC). An out-of-line `= default` copy constructor with a Ref member that has its own copy constructor matched first try; 8-byte float pairs copy as movsd, a 4-float block as movups.
