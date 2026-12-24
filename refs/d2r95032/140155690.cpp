#include "D2R/Allocator.h"

unsigned long long sub_00000001400649B0(const char* pszRest, unsigned long long nHash);   // 0x00000001400649B0
bool sub_00000001400A03E0(int nPanel);   // 0x00000001400A03E0
bool sub_00000001400A12D0(int nPanel, bool bOpen);   // 0x00000001400A12D0
// iblis: differs this unit's own view of the types; same registers and sizes
void sub_00000001400F8DE0(void* pTable, unsigned long long nHash, bool* pValue);   // 0x00000001400F8DE0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pData, unsigned long long nSize);   // 0x00000001406577E0

struct Flag_1400A3BB0
{
    char unk0x00[0x10];
    unsigned char* pValue;                      // 0x10
};

struct Node_1400A3BB0
{
    Node_1400A3BB0* pNext;                      // 0x00
    unsigned long long nKey;                    // 0x08
    Flag_1400A3BB0* pEntry;                     // 0x10
};

struct Map_1400A3BB0
{
    unsigned long long nBuckets;                // 0x00
    Node_1400A3BB0** pBuckets;                  // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    Node_1400A3BB0* Find(unsigned long long nKey) const
    {
        if (!pBuckets)
            return 0;
        Node_1400A3BB0** ppSlot = &pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_1400A3BB0* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};

// Looks the key up in the hash map and returns the byte its entry points at, or 0 when absent.
// Internal here: the link knew which registers it leaves alone.
// 0x00000001400A3BB0
static __declspec(noinline) unsigned char sub_00000001400A3BB0(const Map_1400A3BB0* pMap, unsigned long long nKey)
{
    Node_1400A3BB0* pNode = pMap->Find(nKey);
    if (!pNode)
        return 0;
    return *pNode->pEntry->pValue;
}

struct Message_140155690
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
    void* pData;                            // 0x10
    bool bFlag;                             // 0x18
};
struct UI
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Post(Message_140155690* pMessage);
};
struct IHeap_140155690
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
extern void* g_0000000141EF6918;   // 0x0000000141EF6918
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

// Opens the inventory panel: with a controller through the panel manager (after setting the option that goes with it),
// otherwise by toggling panel 1 when panel 8 isn't open.
// 0x0000000140155690
void sub_0000000140155690()
{
    if (g_0000000141EBE4B7)
    {
        if (sub_00000001400A03E0(0x18) || sub_00000001400A3BB0((const Map_1400A3BB0*)g_0000000141EF6918, 0x5C084B9ABBD8DF60ull))
        {
            bool bValue = true;
            sub_00000001400F8DE0(g_0000000141EF6918, 0x56E7D51BC75D3895ull, &bValue);
        }
        unsigned long long nAction = sub_00000001400649B0("penPanel", 0xAF64024C86022D1Eull);
        unsigned long long nTarget = sub_00000001400649B0("anelManager", 0xAF640D4C86023FCFull);
        Message_140155690 m;
        m.pData = nullptr;
        m.bFlag = true;
        m.nTarget = nTarget;
        m.nAction = nAction;
        sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&m), "UISwitcher", 0xB);
        m.bFlag = true;
        if (g_0000000141EF6910)
            g_0000000141EF6910->Post(&m);
        if (m.pData)
            reinterpret_cast<IHeap_140155690*>((char*)&g_0000000141A87F18)->Free(m.pData);
        return;
    }
    if (!sub_00000001400A03E0(8))
        sub_00000001400A12D0(1, true);
}
