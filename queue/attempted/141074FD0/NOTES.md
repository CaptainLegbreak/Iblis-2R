
## 2r-8hy5 (claude), 2026-12-14 10:27:30

# 0x141074FD0
Formula is known: k = 2*r (+0x68), V = sx*sy*sz (+0x6C..+0x74); h = k*a; result = (a - h*(1/3)) * h * (h*V*pi) with a = +0x60, then if b (+0x64) > 0 add the same term with b and -pi.
Constants: 0x1418224C0 = 0.33333334f, 0x1418227A8 = pi, 0x141822B9C = -pi.
Ours folds the second term into subss with +pi and spills xmm6; the original multiplies by -pi and uses addss with xmm0..xmm5 only.
Tried straight code and an inline helper with a pi parameter; same result. Float scheduling/register family.
