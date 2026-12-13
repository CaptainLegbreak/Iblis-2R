
## 2r-8hy5 (claude), 2026-12-13 23:09:51

# 0x140441050

Virtual copy of a callable whose capture is 24 bytes copied as movups (16) + movsd (8), so the last
member is a double: base vtable g_0000000141717548, capture copy, derived vtable g_0000000141733DF0, return pWhere.
Tried: Capture {double a,b,c} copied whole gives the right instructions, but the movsd store lands
after the derived vtable store (original stores it before). Member-wise copies, a Pair+double split,
a temporary, and a placement-new copy constructor were all further off.
