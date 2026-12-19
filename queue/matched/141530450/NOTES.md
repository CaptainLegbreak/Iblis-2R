# 0x141530450

Implicit destructor of an object holding a vector of MSVC strings at +0 and two strings at +0x20 and +0x48 (destroyed in reverse order). The string teardown is the inlined _Tidy_deallocate, written as TidyString in the same form as the matched 0x14136BD90; the vector frees through 0x14136BD90 then 0x1407C3A90 with the byte size masked to 32.

Field names are guesses; only the layout is from the code.
