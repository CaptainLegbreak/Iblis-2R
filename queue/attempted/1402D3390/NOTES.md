
## 2r-mkh0 (esk), 2026-12-17 03:32:17

179/163B baseline. Entry forwarding and stack output argument widths match. Unused original second input is conservatively retained across2D1030 and passed as second formal to2D1180, requiring extra nonvolatile save; native never restores RDX before2D1180, so actual callee has an unresolved omitted second input. No verified/full body for either callee. All eleven forwarded field/value slots retained, no fake unused ABI or marker bypass. One compile; rotate pending real callee signature/body. Original guarded image; recovered pages excluded.
