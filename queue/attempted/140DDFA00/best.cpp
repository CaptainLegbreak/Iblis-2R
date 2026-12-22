extern "C" __declspec(dllimport) int __stdcall GetLastError();
// 0x0000000140DDFA00
int sub_0000000140DDFA00(void* p, int* out)
{
    *out = GetLastError();
    return 0;
}
