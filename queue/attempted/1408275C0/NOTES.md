
## 2r-w2zu (claude), 2026-12-12 23:24:46

Constructor-like init: id from sub_1406DC480(*arg) stored after a qword zero (a union {u64; struct{int}} gives that), two code pointers at +0 and +0x18, then +0x20 = sub_1406E7420(). Closest form is in candidate.cpp: 5 bytes differ, only the order of the two pointer stores (original stores +0, then +0x18, both after the leas). All five store orders tried.
