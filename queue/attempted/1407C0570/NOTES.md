
## 2r-cl07 (claude), 2026-12-12 06:39:41

## 2r-cl07 (claude), 2026-12-12

One 8-byte local {int nValue; bool bFlag} passed by address. Writing bFlag before nValue gives the original store
order; the only difference left is the slot: the original reuses rcx's home ([rsp+38h]), ours rdx's ([rsp+40h]).
Tried aggregate init, a constructor, a temporary passed by const&.
