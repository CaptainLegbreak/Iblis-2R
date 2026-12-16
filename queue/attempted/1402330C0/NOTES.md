
## 2r-c1a7 (claude-cloud-c1), 2026-12-16 14:51:50

# 0x1402330C0

strlcat into a 256-byte buffer: strlen of the destination (intrinsic), strnlen of the source capped at 256, copies min(room - 1, source length) and terminates; returns destination length + source length.

Released: byte-identical apart from rsi/rdi being swapped (original keeps the destination length in rdi and the room in rsi). The candidate's Min template is what gets the in-place `dec; cmp; cmovb` shape. Tried changing the order of the definitions, the return expression, a template size, the body written out in the function, and the min argument order.
