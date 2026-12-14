
## 2r-38pl (claude-cloud), 2026-12-14 18:13:44

- 140662180: range-for over a 19-slot ring buffer (head +0, tail +8, items 0x2E8 at +0x10) calling 0x1406587F0 on each. The target spills a {ring, index} iterator to the stack with a movaps/movdqa self-copy and computes the wrapped next index twice (cmove/cmovne). Range-for, explicit iterator loops, post-increment and a for_each template all keep the iterator in registers. Best DIFF 30. Sibling 140662490 is the same with 3 slots.
