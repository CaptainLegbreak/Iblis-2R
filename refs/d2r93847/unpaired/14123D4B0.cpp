extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);

extern "C" unsigned long _tls_index;   // 0x00000001435B44C8

__declspec(thread) unsigned long gnLastError;

// 0x000000014123D4B0
void sub_000000014123D4B0(unsigned long nError)
{
    gnLastError = nError;
    SetLastError(nError);
}
