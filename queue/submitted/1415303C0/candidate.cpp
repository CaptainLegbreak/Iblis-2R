extern "C" __declspec(noreturn) void __stdcall _CxxThrowException(void* pObject, _ThrowInfo* pInfo);

struct Error_1415303C0 { void* vtbl; void* p8; void* p10; };

Error_1415303C0* sub_0000000141530390(Error_1415303C0* p); // 0x0000000141530390
extern _ThrowInfo g_0000000141985DA0; // 0x0000000141985DA0

// 0x00000001415303C0
[[noreturn]] void sub_00000001415303C0()
{
    // non-original: the source is `throw Error();`; the project flags have no /EH, so the throw is written out
    Error_1415303C0 error;
    sub_0000000141530390(&error);
    _CxxThrowException(&error, &g_0000000141985DA0);
}
