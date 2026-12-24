// Ported by tools/clone_port.py from the verified 0x00000001414A1D80 (sub_00000001414A1D80): the same code once relocations are masked.
extern "C" __declspec(noreturn) void __stdcall _CxxThrowException(void* pObject, _ThrowInfo* pInfo);

struct Error_1414A1D80 { void* vtbl; void* p8; void* p10; };

Error_1414A1D80* D2Object1414B8B00Strc(Error_1414A1D80* p); // 0x00000001414B8B00
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)
extern _ThrowInfo g_00000001418961E0; // 0x00000001418961E0

// 0x00000001414B8D44
[[noreturn]] void sub_00000001414B8D44()
{
    // non-original: the source is `throw Error();`; the project flags have no /EH, so the throw is written out
    Error_1414A1D80 error;
    D2Object1414B8B00Strc(&error);
    _CxxThrowException(&error, &g_00000001418961E0);
}
