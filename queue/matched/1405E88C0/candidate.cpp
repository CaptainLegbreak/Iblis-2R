extern "C" __declspec(dllimport) void __stdcall RaiseException(unsigned long dwExceptionCode, unsigned long dwExceptionFlags, unsigned long nNumberOfArguments, const unsigned __int64* lpArguments);

// 0x00000001405E88C0
void sub_00000001405E88C0(unsigned long dwExceptionCode, unsigned long dwExceptionFlags)
{
    RaiseException(dwExceptionCode, dwExceptionFlags, 0, nullptr);
}
