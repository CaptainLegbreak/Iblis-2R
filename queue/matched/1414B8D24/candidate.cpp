extern "C" __declspec(noreturn) void __stdcall _CxxThrowException(void* pObject, _ThrowInfo* pInfo);

struct Error_1414B8D24 { void* vtbl; void* p8; void* p10; };

Error_1414B8D24* sub_00000001414B8AA4(Error_1414B8D24* p); // 0x00000001414B8AA4
extern _ThrowInfo g_0000000141896048; // 0x0000000141896048

// 0x00000001414B8D24
[[noreturn]] void sub_00000001414B8D24()
{
    // non-original: the source is `throw Error();`; the project flags have no /EH, so the throw is written out
    Error_1414B8D24 error;
    sub_00000001414B8AA4(&error);
    _CxxThrowException(&error, &g_0000000141896048);
}
