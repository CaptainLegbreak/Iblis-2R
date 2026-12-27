#include <atomic>

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct Source_141321F90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release(void* pItem);
};

struct Item_141322870
{
    void* p00;                              // 0x00
    unsigned long long nSize;               // 0x08
    void* pTag;                             // 0x10
    const void* pData;                      // 0x18
};

extern Source_141321F90* g_0000000141D21388;   // 0x0000000141D21388
extern std::atomic<bool> g_0000000141D205D9;   // 0x0000000141D205D9
// iblis: differs shared with another thread: this loop polls it and clears it with plain one-byte accesses
extern std::atomic<bool> g_0000000141D205DB;   // 0x0000000141D205DB

bool sub_00000001413218B0();   // 0x00000001413218B0
void sub_0000000141321A40(unsigned char nState, int nStatus);   // 0x0000000141321A40
Item_141322870* sub_0000000141321BF0();   // 0x0000000141321BF0
int sub_0000000141321FE0(Item_141322870* pCore);   // 0x0000000141321FE0
Item_141322870* sub_0000000141322630();   // 0x0000000141322630

// 0x00000001413221F0
int sub_00000001413221F0()
{
    int nStatus = 0;
    if (!g_0000000141D205DB.load(std::memory_order_acquire))
    do
    {
        Item_141322870* pMessage = sub_0000000141322630();
        if (pMessage)
            g_0000000141D21388->Release(pMessage);
        if (!g_0000000141D205D9.load(std::memory_order_acquire))
        {
            Sleep(1000);
            continue;
        }
        g_0000000141D205D9.store(false, std::memory_order_release);
        if (!sub_00000001413218B0())
        {
            sub_0000000141321A40(2, 0);
            continue;
        }
        Item_141322870* pCore = sub_0000000141321BF0();
        if (!pCore)
            continue;
        nStatus = sub_0000000141321FE0(pCore);
        sub_0000000141321A40(1, nStatus);
    } while (!g_0000000141D205DB.load(std::memory_order_acquire));
    return nStatus;
}
