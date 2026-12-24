extern "C" __declspec(noreturn) void __stdcall _CxxThrowException(void* pObject, _ThrowInfo* pInfo);

struct Error_1414A1D80 { void* vtbl; void* p8; void* p10; };

Error_1414A1D80* sub_00000001414A1D50(Error_1414A1D80* p); // 0x00000001414A1D50
extern _ThrowInfo g_0000000141897410; // 0x0000000141897410

// 0x00000001414A1D80
[[noreturn]] void sub_00000001414A1D80()
{
    // non-original: the source is `throw Error();`; the project flags have no /EH, so the throw is written out
    Error_1414A1D80 error;
    sub_00000001414A1D50(&error);
    _CxxThrowException(&error, &g_0000000141897410);
}
