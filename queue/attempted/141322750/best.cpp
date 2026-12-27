#include <atomic>
struct Source_141321F90
{
    virtual void Slot0();
    virtual void* Slot1(unsigned long long nSize);
    virtual void Release(void* pItem);
};
extern Source_141321F90* g_0000000141D21388;   // 0x0000000141D21388
extern std::atomic<bool> g_0000000141D205DA;   // 0x0000000141D205DA
extern void* g_0000000141D21398;   // 0x0000000141D21398
bool sub_00000001413227B0(void* pUnused, const void* pData, unsigned int nSize);   // 0x00000001413227B0

// Gives back the item that is still held, then sends the data.
// 0x0000000141322750
bool sub_0000000141322750(void* pUnused, const void* pData, unsigned int nSize)
{
    if (g_0000000141D21398 && g_0000000141D205DA)
    {
        g_0000000141D21388->Release(g_0000000141D21398);
        g_0000000141D21398 = nullptr;
    }
    return sub_00000001413227B0(nullptr, pData, nSize);
}
