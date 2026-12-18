extern "C" __declspec(dllimport) int __stdcall FlushFileBuffers(void* hFile);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
extern unsigned long g_0000000141E9C0E8;   // 0x0000000141E9C0E8

// 0x000000014122B630
unsigned long sub_000000014122B630(void** phFile)
{
    if (!FlushFileBuffers(*phFile))
    {
        return GetLastError();
    }

    return g_0000000141E9C0E8;
}
