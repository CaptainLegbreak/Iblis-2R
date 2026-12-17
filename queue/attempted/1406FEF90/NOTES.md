
## 2r-mkh0 (esk), 2026-12-16 23:52:09

Documented original compatibility runner, recovered pages excluded. Inferred96B record: DWORD id0, three24B parts (QWORD,QWORD,DWORD), finalQWORDs50/58. Native member-wise leaf159B uses R11 output and R10 relative-pointer delta with sourceIV+28. Straight scalar field loop128B usesR9 output plusRCX sourceIV+10; all field offsets copied correctly. Copy-constructor manual placement remains128; std::uninitialized_copy noexcept139, throwing ctor195 with EH. No close byte match or recovered identity;5 bounded compiles. Need actual nested copy/iterator mechanism; no padding or external compilation used.
