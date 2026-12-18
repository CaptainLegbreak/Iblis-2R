extern "C" __declspec(dllimport) void* __stdcall GetProcessHeap();
extern "C" __declspec(dllimport) int __stdcall HeapFree(void* hHeap, unsigned long dwFlags, void* lpMem);

// 0x00000001416441E0
int sub_00000001416441E0(void* pMemory)
{
    return HeapFree(GetProcessHeap(), 0, pMemory);
}
