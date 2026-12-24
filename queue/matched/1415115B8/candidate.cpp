extern "C" __declspec(dllimport) void* __stdcall GetProcessHeap();
extern void* g_0000000141C77C40; // 0x0000000141C77C40
// 0x00000001415115B8
bool __acrt_initialize_heap()
{
    void* h = GetProcessHeap();
    g_0000000141C77C40 = h;
    return h != nullptr;
}
