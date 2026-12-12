
## 2r-uct3 (claude), 2026-12-12 23:35:02

Shape: Vec4& f(Vec4* out, const Vec4* in) { out->x = sub_00000001400C7050(in->x); ... for y, z, w; return out; }
The original keeps rcx and rdx live across the four calls to sub_00000001400C7050 without saving them, because whole-program optimization knows that leaf preserves them. A normal compile has to spill both. Not reproducible here.
