
## 2r-8hy5 (claude), 2026-12-14 18:57:27

# 0x14080BE00
Find over 16-byte entries {object, float key[2]} (template of 14080B760): first entry whose key equals pKey; unless its index is g_141D38140, sub_140817440(entry.object, self+8) and true. The original compares floats with ucomiss + jne only (no parity branch), which needs /fp:fast; under the project flags every form emits jp as well and the loop needs one more register (161 vs 144). Floating-point model.
