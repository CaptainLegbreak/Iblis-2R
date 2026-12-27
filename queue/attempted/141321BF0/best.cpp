// iblis: std:c++17
#include <atomic>
#include <cstring>

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct Source_141321F90
{
    virtual void Slot0();
    virtual void* Slot1(unsigned long long nSize);
    virtual void Release(void* pItem);
};
struct Item_141322870
{
    void* p00;                              // 0x00
    unsigned long long nSize;               // 0x08
    void* pTag;                             // 0x10
    const void* pData;                      // 0x18
};
// The first message of a core starts with this header.
struct CoreHeader_141321BF0
{
    int nMagic;                             // 0x00  "WMP"
    unsigned int nCoreSize;                 // 0x04
};

extern Source_141321F90* g_0000000141D21388;   // 0x0000000141D21388
extern std::atomic<bool> g_0000000141D205D9;   // 0x0000000141D205D9
// iblis: differs shared with another thread: this loop polls it with plain one-byte reads
extern std::atomic<bool> g_0000000141D205DB;   // 0x0000000141D205DB
Item_141322870* sub_0000000141322630();   // 0x0000000141322630

// Collects the messages of one core into a single item. Null when it is cancelled or the messages are wrong.
// 0x0000000141321BF0
Item_141322870* sub_0000000141321BF0()
{
    unsigned int nMaxSize = 0;
    Item_141322870* pCore = nullptr;
    // non-original: an empty loop that leaves no code; it settles the register choice below
    for (int nOnce = 1; nOnce; --nOnce) {}
    char* pEnd = nullptr;
    bool bFirst = true;
    if (!g_0000000141D205DB)
    do
    {
        Item_141322870* pItem = sub_0000000141322630();
        if (pItem)
        {
            if (bFirst)
            {
                const CoreHeader_141321BF0* pHeader = (const CoreHeader_141321BF0*)pItem->pData;
                if (pHeader->nMagic != 0x504D57)
                    break;
                nMaxSize = pHeader->nCoreSize + 300;
                if (nMaxSize > 0x40000)
                    break;
                if (nMaxSize == pItem->nSize + sizeof(Item_141322870))
                    return pItem;
                pCore = (Item_141322870*)g_0000000141D21388->Slot1(nMaxSize);
                if (!pCore)
                    break;
                memcpy(pCore, pItem, pItem->nSize + sizeof(Item_141322870));
                pEnd += pItem->nSize + sizeof(Item_141322870) + (unsigned long long)pCore;
                bFirst = false;
            }
            else
            {
                unsigned int nReceived = (unsigned int)(pItem->nSize - (unsigned long long)pCore + (unsigned long long)pEnd);
                if (nReceived > nMaxSize)
                    break;
                memcpy(pEnd, pItem + 1, pItem->nSize);
                pEnd += (unsigned int)pItem->nSize;
            }
            g_0000000141D21388->Release(pItem);
            const unsigned long long nTotal = nMaxSize;
            if ((unsigned long long)(pEnd - (char*)pCore) == nTotal)
            {
                pCore->nSize = nTotal;
                pCore->pData = pCore + 1;
                return pCore;
            }
        }
        if (g_0000000141D205D9)
            break;
        Sleep(10);
    } while (!g_0000000141D205DB);
    if (!pCore)
        g_0000000141D21388->Release(pCore);
    return nullptr;
}
