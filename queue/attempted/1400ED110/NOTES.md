
## 2r-8hy5 (claude), 2026-12-22 11:48:56Z

# 1400ED110 (2r-8hy5)
A lambda's operator()(float angle) with seven reference captures (direction, placer, a, b, fitter, best score, best
point): rotate the direction by the angle (cosf/sinf), point = placer.Place(a, b, rotated) (member, 0x1400ECA00),
fit = fitter.Fit(fitter.nCount, point, b, &score) (member, 0x1400EC840); if score > best, store score and fit.
best.cpp is 2 bytes from EQUAL (written as a struct with reference members and operator(); the rotation must be an
inline helper taking the vector BY VALUE, `Rotate(Vec2 v, float a)`, to get the original's register use).
The only difference: the original returns Fit's result into the same home slot as Place's (rsp+0x90, r8's home);
ours gives it its own slot (rsp+0x98), so `lea rdx,[rsp+0x98]` and the final `movsd xmm0,[rsp+0x98]`. homeslot.py
cannot rename it (two of our slots map to one). Tried: `point = Fit(.., point, ..)` (adds a temp and a copy, 281 B),
a nested call (Place's temp moves to 0x98 and &b is kept in rbx), a scoped block, const&/copy forms, an inline settle
helper, constructors on the vector, and all 24 declaration orders of the locals.
