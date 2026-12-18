extern "C" __declspec(dllimport) void* __stdcall GetProcessHeap();
extern "C" __declspec(dllimport) void* __stdcall HeapAlloc(void* hHeap, unsigned long dwFlags, unsigned long long dwBytes);

// 0x00000001416441B0
void* sub_00000001416441B0(unsigned long long nSize)
{
    return HeapAlloc(GetProcessHeap(), 0, nSize);
}
