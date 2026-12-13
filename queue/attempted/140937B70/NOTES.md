
## 2r-whbo (claude), 2026-12-13 07:10:39

Copies a counted reference out of a member (take a reference with lock inc, as 0x140614030 does) and drops it at once (the 0x140614050 release: Destroy(0), then the free hook or sub_1407E3030), returning true.
The original tests the pointer a second time after the increment; MSVC removes that test in every same-unit form we tried (copy constructor, getter returning by value, delegating constructor, release through a pointer-to-pointer). 0x140614030 and 0x140614050 exist out of line, so this is most likely LTCG inlining them after the null test was threaded. Not reached.
