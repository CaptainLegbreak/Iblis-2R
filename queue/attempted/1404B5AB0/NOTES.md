
## 2r-8hy5 (claude), 2026-12-14 13:58:07

# 0x1404B5AB0

Checks the unit and the target (x, y both set), runs sub_1404B59E0 with the same four arguments, then sets AI command 4
(target x/y, 0x14, 10) and returns sub_1404B59E0's bool. Shape and fields are in best source.
Left: the original calls sub_140339B40 without setting rcx (the game): LTCG knows sub_1404B59E0 leaves rcx intact, so it
never saves the game pointer (no extra callee-saved register, smaller frame). Ours must keep the game across the
first call. LTCG register knowledge family (rcx is outside the dropped-argument tolerance).
The tree declares sub_1404B59E0 as void(); it takes this function's four arguments and returns a bool.
