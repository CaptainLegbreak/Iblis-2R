extern "C" int __cdecl memcmp(const void* p1, const void* p2, unsigned long long n);
extern "C" unsigned long long __cdecl strlen(const char* s);

struct Item_1407728C0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual const char* GetName();
    char pad08[0x30];
    int nKind;                              // 0x38
};

struct RefObject_000000014152BA30
{
    char pad00[0x18];
    Item_1407728C0** ppItems;               // 0x18
    unsigned int nItems;                    // 0x20
};
extern RefObject_000000014152BA30* g_0000000141D3AF50;   // 0x0000000141D3AF50

struct Name_1407728C0
{
    const char* pText;                      // 0x00
    unsigned int nLength;                   // 0x08
};

static __forceinline Item_1407728C0* FindKindOne_1407728C0(const Name_1407728C0* pName)
{
    RefObject_000000014152BA30* pRegistry = g_0000000141D3AF50;
    for (unsigned int i = 0; i < pRegistry->nItems; ++i)
    {
        Item_1407728C0* pItem = pRegistry->ppItems[i];
        if (pItem->nKind != 1)
            continue;
        const char* szName = pItem->GetName();
        unsigned int nLength = szName ? (unsigned int)strlen(szName) : 0;
        if (pName->nLength == nLength && (!nLength || !memcmp(pName->pText, szName, nLength)))
            return pItem;
    }
    return nullptr;
}

// Finds the registered item of kind 1 whose name equals pName; null for an empty name or none found.
// 0x00000001407728C0
Item_1407728C0* sub_00000001407728C0(const Name_1407728C0* pName)
{
    if (!pName->nLength)
        return nullptr;
    return FindKindOne_1407728C0(pName);
}
