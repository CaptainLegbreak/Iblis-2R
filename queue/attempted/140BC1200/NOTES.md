
## 2r-5d28 (claude), 2026-12-13 00:18:36

std::error_category-style message(): looks up the text for a code (0x1415483DC) and builds a small-buffer string from it
(inline string ctor + strlen, then Assign 0x1407C3660). Best try is 14 bytes off: the original schedules
`mov r8,-1` between the size and capacity stores and indexes the strlen loop as [rax+r8]; every form tried (intrinsic
strlen, hand loops, all store orders, member returning by value, placement new) hoists `mov r8,-1` above the stores.
