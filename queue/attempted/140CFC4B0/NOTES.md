
## 2r-8osc (claude), 2026-12-23 20:21:03Z

FMOD::Channel::set3DMinMaxDistance, the member inlined into the public function. Every instruction is the original's; the pointer walked over
apReal[] and the loop counter have rsi and ebp where the original has r14 and esi. Reading the mode once into a local gave the rest.
Tried: a pointer loop, while, the counter declared first, long long, a one-member class, a helper for the loop, C++17, one run of asmclimb.py (690).
The same loop is in other FMOD Channel functions, so a solution there will fit here.
