extern "C" __declspec(dllimport) void __stdcall RaiseException(unsigned long dwExceptionCode, unsigned long dwExceptionFlags, unsigned long nNumberOfArguments, const unsigned __int64* lpArguments);

// 0x0000000140658200
void sub_0000000140658200(unsigned long dwExceptionCode, unsigned long dwExceptionFlags)
{
    RaiseException(dwExceptionCode, dwExceptionFlags, 0, nullptr);
}
