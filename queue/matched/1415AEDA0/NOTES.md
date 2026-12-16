# 1415AEDA0 lessons
- atexit destructor of a static object: members torn down in reverse (array helper, owned buffer freed via sub_140BB4BD0()->Free when the capacity word is not negative, an 8-entry 0xB8 array destroyed from the end, a list, then Tables_1400D5330's destructor as a tail call).
- `long long nCount = 8;` declared before the end pointer gives `mov edi,8` before the lea.
- A marker comment must hold only the address; extra words after it drop the marker.
- consistency.py reads an in-class `~Name();   // 0x...` marker as `Name`, not `~Name`, and reports INCONSISTENT. Declaring it in the class as `Name::~Name();   // 0x...` (MSVC accepts the extra qualification) passes.
