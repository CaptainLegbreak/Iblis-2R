#include <atomic>
struct Source_141321F90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release(void* pItem);
};
extern Source_141321F90* g_0000000141D21388;   // 0x0000000141D21388
extern std::atomic<bool> g_0000000141D205DA;   // 0x0000000141D205DA
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001414E2EA0
struct Item_141322870
{
    void* p00;                              // 0x00
    unsigned long long nSize;               // 0x08
    void* pTag;                             // 0x10
    const void* pData;                      // 0x18
};
Item_141322870* sub_0000000141322630();   // 0x0000000141322630

// Copies the next waiting item out: its data, size and tag. False when the source is closed.
// 0x0000000141322870
bool sub_0000000141322870(void** ppTag, void* pBuffer, int* pSize)
{
    if (!g_0000000141D205DA)
        return false;
    *pSize = 0;
    Item_141322870* pItem = sub_0000000141322630();
    if (pItem)
    {
        memcpy(pBuffer, pItem->pData, pItem->nSize);
        *pSize = static_cast<int>(pItem->nSize);
        if (ppTag)
            *ppTag = pItem->pTag;
        g_0000000141D21388->Release(pItem);
    }
    return true;
}
