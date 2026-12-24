
## 2r-gg31 (claude), 2026-12-12 22:00:35

LTCG: the original calls sub_14144F570 with rcx = pObject and then tail-jumps to it again with rcx unchanged, so
the link-time code generator knew the callee leaves rcx intact. Compiled per unit, MSVC must keep pObject in rbx
(push rbx / mov rcx,rbx), 58 bytes against 48. The source shape is right: `if (state->n3D0 <= 0) { state->n3D0 =
v; if (f(p)) f(p); }` with void return.
