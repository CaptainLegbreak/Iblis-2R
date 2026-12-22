extern "C" __declspec(dllimport) void* __stdcall GetProcessHeap();
extern void* g_0000000141D66E48; // 0x0000000141D66E48
// 0x000000014159FC78
bool __acrt_initialize_heap()
{
    void* h = GetProcessHeap();
    g_0000000141D66E48 = h;
    return h != nullptr;
}
