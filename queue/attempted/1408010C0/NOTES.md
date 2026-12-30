
## 2r-l38k (claude), 2026-12-30 10:33:56Z

2r-l38k, 2026-12-30: the logic is right with the real EnTT templates (52 of 81 instructions still differ, mostly registers). The registry view comes by value from 0x14083F170, begin() is 0x1404C4410 out of line, end() is
the library's own inlined body with 0x1404C5410 for the empty view, and the component is the one listed second (`exclude_t<>, Other, This`), an 8-byte struct whose pointer is returned.
Open: the image reads both pool pointers and the driving pool right after the first begin() and uses them again after the second begin(), as if it knew that begin() doesn't change the view. Giving begin() and
0x1404C5410 their bodies out of line in the unit (also in an unnamed namespace) didn't do it. It also stores rcx in its home slot first, though the parameter is never read, and the 8-byte array of unchecked pools sits in that slot.
