extern "C" __declspec(noreturn) void __stdcall _CxxThrowException(void* pObject, _ThrowInfo* pInfo);

struct Error_141547364 { void* vtbl; void* p8; void* p10; };

Error_141547364* sub_00000001415470E4(Error_141547364* p); // 0x00000001415470E4
extern _ThrowInfo g_00000001419849B0; // 0x00000001419849B0

// 0x0000000141547364
[[noreturn]] void sub_0000000141547364()
{
    // non-original: the source is `throw Error();`; the project flags have no /EH, so the throw is written out
    Error_141547364 error;
    sub_00000001415470E4(&error);
    _CxxThrowException(&error, &g_00000001419849B0);
}
