// Returns the item the bank panel's cursor is on: from the shared stash's pages when the panel shows one, otherwise from the
// player's own list; null when the index is past the end.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Array_1401EBDB0;
void sub_00000001401EBDB0(Array_1401EBDB0* pThis, Array_1401EBDB0* pOther);   // 0x00000001401EBDB0

struct Items_1401EBBA0
{
    void** pData;                           // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10: the top bit is set when the storage is not owned

    __forceinline Items_1401EBBA0() : pData(nullptr), nCount(0)
    {
        nCapacity = 0;
    }
    __forceinline void Free()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};
struct Raw_1401EBBA0
{
    void** pData;                           // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10: the top bit is set when the storage is not owned

    __forceinline void Free()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Unit;
struct Widget;
struct Inventory;
struct Node;
struct Storage;
struct Array_1400959F0;
struct PointerArray_285B30;
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
void* GetPlayerData(Unit* pUnit);   // 0x000000014027D6D0
bool sub_00000001401EBB30(Widget* root);   // 0x00000001401EBB30
Array_1400959F0* sub_0000000140285A40(Array_1400959F0* out, Inventory* inv);   // 0x0000000140285A40
// iblis: differs the third parameter is only the callee's cursor; nothing is passed for it
PointerArray_285B30* sub_0000000140285B30(PointerArray_285B30* self, Storage* source);   // 0x0000000140285B30

struct BankPanel_1401EBBA0
{
    char unk0x000[0x168];
    unsigned long long nPlayerIndex;        // 0x168
    unsigned long long nSharedIndex;        // 0x170
};

// Moves a just returned list into the empty one. The original frees the empty list's null storage first.
static __forceinline void Take(Items_1401EBBA0& tItems, void**& pData, void* pNew)
{
    if (&tItems != pNew)
    {
        sub_0000000140BB4BD0()->Free(nullptr);
        sub_00000001401EBDB0((Array_1401EBDB0*)&tItems, (Array_1401EBDB0*)pNew);
        pData = tItems.pData;
    }
}

// 0x00000001401EBBA0
void* sub_00000001401EBBA0(BankPanel_1401EBBA0* pPanel)
{
    void* pResult = nullptr;
    void** pData = nullptr;
    Items_1401EBBA0 tItems;
    Raw_1401EBBA0 tNew;                     // either branch's returned list
    unsigned long long nIndex;
    if (sub_00000001401EBB30((Widget*)pPanel))
    {
        Take(tItems, pData, sub_0000000140285B30((PointerArray_285B30*)&tNew, (Storage*)GetPlayerData(sub_0000000140073B10(g_PlayerIndex))));
        tNew.Free();
        nIndex = pPanel->nSharedIndex;
    }
    else
    {
        sub_0000000140073B10(g_PlayerIndex);

        Take(tItems, pData, sub_0000000140285A40((Array_1400959F0*)&tNew, (Inventory*)GetPlayerData(sub_0000000140073B10(g_PlayerIndex))));
        tNew.Free();
        nIndex = pPanel->nPlayerIndex;
    }
    if (nIndex < tItems.nCount)
        pResult = pData[nIndex];
    if (!(tItems.nCapacity & 0x8000000000000000ull))
        sub_0000000140BB4BD0()->Free(pData);
    return pResult;
}
