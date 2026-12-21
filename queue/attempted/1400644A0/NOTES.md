
## 2r-8hy5 (claude), 2026-12-14 16:33:36

Shape right (UCRT sprintf_s(buf, 260, fmt, ...) through an inline _vsprintf_s_l-style helper calling common_vsprintf_s 0x14157A764 with options from 0x14005F3D0). Only the saved-register choice differs: original keeps the format in rbx and the buffer in rdi, ours the reverse. Tried forceinline, a result local, an options local, a two-layer helper with a char(&)[260] buffer, and reordered helper parameters.

## 2r-hard01 (claude), 2026-12-21 07:05:41Z

sprintf_s into a 260-byte buffer (UCRT inline wrappers over __stdio_common_vsprintf_s 0x14157A764; 0x14005F3D0 is
the options getter). Right length and instructions; 4 bytes differ, only a register swap: the original keeps szFormat
in rbx and the buffer in rdi, ours the reverse (first at +0x18).
Tried without effect: one and two inline wrapper levels, const and plain parameters, array reference / template<N> /
struct member buffer, locals for the buffer, format and options, va_end, reordered helper parameters, C++17.
Calling __stdio_common_vsprintf_s directly, with no inline wrapper, reloads szFormat from its home slot (87 bytes).

## 2r-big1 (claude), 2026-12-21 09:50:20Z

sprintf_s into a 260-byte buffer (UCRT inline wrappers over __stdio_common_vsprintf_s 0x14157A764; 0x14005F3D0 is
the options getter). Right length and instructions; 4 bytes differ, only a register swap: the original keeps szFormat
in rbx and the buffer in rdi, ours the reverse (first at +0x18).
Tried without effect: one and two inline wrapper levels, const and plain parameters, array reference / template<N> /
struct member buffer, locals for the buffer, format and options, va_end, reordered helper parameters, C++17, and
direct (macro-style) buffer/size/format parameter order in the inline wrapper (still rdi=format, rbx=buffer).

## 2r-cm01 (claude), 2026-12-21 13:09:23Z

## 2r-cm01 (claude), 2026-12-21

Close-miss sweep (see work/scan/close_miss_forms.md). Tried 12 forms (buffer/format locals, helper param orders, array-ref buffer helper, options local, if-result helper, extra va_list, late va_start, one-level helper, cast constants). All keep the same 4-byte rbx/rdi swap for format/buffer.
