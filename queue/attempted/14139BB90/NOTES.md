
## 2r-8hy5 (claude), 2026-12-14 18:29:02

# 0x14139BB90
Compiler-generated virtual-base destructor of a std string stream (vbtable offsets at +4, vtables 0x141802B40 / 0x1417FAC20 / 0x1417FAA30, destroys the stringbuf at +8 via sub_14139CBA0, then tail-calls std::ios_base::_Ios_base_dtor on the ios at +0xA8). Needs the real <sstream> instantiation; not reproducible by hand without the STL headers.
