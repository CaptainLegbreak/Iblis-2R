# 140CEC390

Twin 140CBAC30 (133 B) differs only in the two trailing zero fields: original writes `mov qword [rbx+0x1a0],0` and `mov qword [rbx+0x1a8],0` (imm32 stores, 11 B each) around the vtable store (`n1A0`, vtable, `mov rax,rbx`, `p1A8`). Our closest source is 132 B (6 B short) because MSVC shares `xor ecx,ecx` and uses `mov [mem],rcx` (7 B each), and hoists the vtable lea before the zero stores. Tried volatile fields/vtable, separate memset per field, inline Init helpers, barriers; none gives the immediate stores in the original order.

## 2r-twin4 (claude), 2026-12-21 19:29:31Z

# 140CEC390

Twin 140CBAC30 (133 B) differs only in the two trailing zero fields: original writes `mov qword [rbx+0x1a0],0` and `mov qword [rbx+0x1a8],0` (imm32 stores, 11 B each) around the vtable store (`n1A0`, vtable, `mov rax,rbx`, `p1A8`). Our closest source is 132 B (6 B short) because MSVC shares `xor ecx,ecx` and uses `mov [mem],rcx` (7 B each), and hoists the vtable lea before the zero stores. Tried volatile fields/vtable, separate memset per field, inline Init helpers, barriers; none gives the immediate stores in the original order.
