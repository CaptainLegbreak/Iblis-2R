
## 2r-c104 (claude), 2026-12-22 05:02:51Z

vector::EmplaceBack(const T&) with Reserve inlined, returning the new element. Same shape as 0x1407BBF40, 0x140C525B0 and
0x141313EB0 (matched). Element 0x790: 16 plain bytes, an object at +0x10 (moved by 0x1402C8100, copied by 0x1402C8000,
destroyed by 0x140087380), a bool at +0x780, two ints at +0x784 and +0x788.
What is left: the original's copy loop has two extra induction pointers, both at the first int (&p->n784 and
&pOut->n784), beside p itself; ours bases on +0x780 or +0x10. That costs it one more saved register, so every other
register differs too. Tried for the two ints: plain members, a pair with a copy constructor, delegating (a, b)
constructor, operator=, placement new in the body, copying helpers, memcpy, an array with a copy loop, array of a class,
std::tuple<int, int>, relaxed atomics; both loop increments; C++14 and C++17.
