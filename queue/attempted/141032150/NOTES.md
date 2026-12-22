
## 2r-cl07 (claude), 2026-12-22 07:48:32Z

# 0x141032150 notes (2r-cl07, Dec 22)

Applies any pending change (sub_141032BD0(this, pending), then pending = 0). With a non-zero scale at +0x28, the scaled rect at +0x18 becomes the int rect at +8 times 1/scale, built lane by lane (`v.m128_f32[i] = ...`) and truncated with cvttps2dq. With a zero scale both rects are cleared through sub_141032140 (the source rect only when +0x2C is 0).

The unit needs `// iblis: fp:fast`: the compare is a single ucomiss/je. With that, candidate.cpp differs only in the frame: the original reserves 0x40 bytes (sub rsp,0x40, temporaries at rsp+0x20), ours 0x30. Named temporaries in separate scopes, a rect temporary, a vector class with a constructor and an unused __m128 local did not widen it. Something in the original holds 16 more bytes of stack that is optimised away.
