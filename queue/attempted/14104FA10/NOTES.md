
## 2r-w2zu (claude), 2026-12-12 23:08:34

## 2r-w2zu (claude), 2026-12-12

float: r = y*x*(x*PI); if (z > 0) r += y*z*(z*-PI) (x,y,z at +0x60/+0x64/+0x68). The sibling 0x141075060 matched with an inline helper Term(scale, value) = scale*value*(value*K) and the three fields read into locals first. Here MSVC folds the -PI term into subss with the shared PI register (66 B); the original keeps a separate -PI constant and addss (63 B). Tried helper with a factor argument; not yet tried a separate non-literal factor.
