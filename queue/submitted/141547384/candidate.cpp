// Ported by tools/clone_port.py from the verified 0x00000001415303C0 (sub_00000001415303C0): the same code once relocations are masked.
extern "C" __declspec(noreturn) void __stdcall _CxxThrowException(void* pObject, _ThrowInfo* pInfo);

struct Error_1415303C0 { void* vtbl; void* p8; void* p10; };

Error_1415303C0* D2Object141547140Strc(Error_1415303C0* p); // 0x0000000141547140
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)
extern _ThrowInfo g_0000000141984B48; // 0x0000000141984B48

// 0x0000000141547384
[[noreturn]] void sub_0000000141547384()
{
    // non-original: the source is `throw Error();`; the project flags have no /EH, so the throw is written out
    Error_1415303C0 error;
    D2Object141547140Strc(&error);
    _CxxThrowException(&error, &g_0000000141984B48);
}
