
## 2r-cl07 (claude), 2026-12-22 05:03:28Z

# 0x140D7FE30 notes (2r-cl07)

Same handle lookup as the matched sibling 140D7F510, then forwards eight floats (xmm1-xmm3 plus five stack values) to 0x140D996B0. Eight floats in this order look like FMOD Ex Channel::setSpeakerMix (front left/right, center, LFE, back left/right, side left/right); that name is a guess from the shape only.

Result: the lookup part lines up. The gap (203 vs 299 bytes) is that our build turns the final call into a tail jump, while the original keeps a 0x50 frame, copies the five stack floats into the outgoing slots and makes a real call, then returns through separate epilogues.

Tried with no change: storing the result in a local first, a 32-bit handle cast, an if-with-initialiser. None stopped the tail jump.

Next idea: find what blocks the tail call in the original (a hidden extra callee parameter, a different callee prototype, or a member call on a class with a destructor in scope).
