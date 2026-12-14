
## 2r-8hy5 (claude), 2026-12-14 09:38:05

# Protobuf serialize-to-array (three has-bit fields, then unknown fields)

Logic is complete and follows the tree template 1411841A0. The original keeps `this` in a volatile register (r10/r11) across the field writer calls, which is LTCG knowledge of the callees' register use; our compile must save it in rbx (push/pop, sub rsp 0x20), so the size and every later offset differ.
