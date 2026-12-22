
## 2r-cl07 (claude), 2026-12-22 05:43:04Z

# 0x140618390 notes (2r-cl07, Dec 22)

Calls the protected function 0x140617B20 (with this+0x128 as a value, an out vector at rsp+0x40 and a flag 1). On success it writes two scaled components of the result vector (x and z, each times a float constant) to the two out pointers and returns true; otherwise it returns false.

Not attempted further: between 0x1406183D5 and 0x140618443 the bytes don't decode as compiler output (a linear run of unrelated instructions straight after the call returns). That looks like protection code placed inside this function, not something a source can produce. Treat it like the protected callee until that span is understood.
