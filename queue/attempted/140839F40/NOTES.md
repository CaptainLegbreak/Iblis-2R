
## 2r-8hy5 (claude), 2026-12-14 05:55:49

# 140839F40

Uninitialized move of Bound_14090E7A0 elements (0xC0 bytes: Payload_1402A5F00 through sub_1402A5050, int +0xB8, flag +0xBC). Body matches in content, but the original strength-reduces the loop differently: one pointer at the source flag (+0xBC) plus a dest-minus-source byte offset for the int/flag stores, with a separate dest pointer for the call. Ours keeps two plain pointers. Induction-variable family.
