struct Registry_1409A3300;
void sub_00000001409A3300(Registry_1409A3300* pThis, int nId, void* pPayload);   // 0x00000001409A3300
struct Owner_14088FB00
{
    void Add(void* pItem);   // 0x000000014088FB00
};
extern char g_0000000141C1C7A8[];   // 0x0000000141C1C7A8
extern Registry_1409A3300 g_0000000141C1D818;   // 0x0000000141C1D818
extern void* g_0000000141CFB920;   // 0x0000000141CFB920

struct Releaser_14094EA10
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Release(void* pObject);    // 0x10
};

struct List_14094EA10
{
    void** pData;                           // 0x00
    unsigned long long nCount;              // 0x08
    char pad10[0x38 - 0x10];
};

struct Resources_14094EA10
{
    void* aTables[3];                       // 0x00
    void* aPayloads[3];                     // 0x18
    List_14094EA10 aLists[3];               // 0x30
    void* aObjects[3];                      // 0xD8
};

// Releases the three slots' table entries, payloads, listed payloads and objects, clearing each.
// 0x000000014094EA10
void sub_000000014094EA10(Resources_14094EA10* pResources)
{
    for (int i = 0; i < 3; ++i)
    {
        if (pResources->aTables[i])
        {
            ((Owner_14088FB00*)g_0000000141C1C7A8)->Add(pResources->aTables[i]);
            pResources->aTables[i] = nullptr;
        }
        if (pResources->aPayloads[i])
        {
            sub_00000001409A3300(&g_0000000141C1D818, 2, pResources->aPayloads[i]);
            pResources->aPayloads[i] = nullptr;
        }
        List_14094EA10* pList = &pResources->aLists[i];
        void** p = pList->pData;
        void** pEnd = p + pList->nCount;
        for (; p != pEnd; ++p)
        {
            if (*p)
                sub_00000001409A3300(&g_0000000141C1D818, 2, *p);
        }
        pList->nCount = 0;
        if (pResources->aObjects[i])
        {
            ((Releaser_14094EA10*)g_0000000141CFB920)->Release(pResources->aObjects[i]);
            pResources->aObjects[i] = nullptr;
        }
    }
}
