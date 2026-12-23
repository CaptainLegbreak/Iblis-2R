struct Registry_140A15F10;
void sub_0000000140A15F10(Registry_140A15F10* pThis, int nId, void* pPayload);   // 0x0000000140A15F10
struct Owner_1409010A0
{
    void Add(void* pItem);   // 0x00000001409010A0
};
extern char g_0000000141D0B978[];   // 0x0000000141D0B978
extern char g_0000000141D0C9E8[];   // 0x0000000141D0C9E8
extern void* g_0000000141DEAF30;   // 0x0000000141DEAF30

struct Releaser_1409C1660
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Release(void* pObject);    // 0x10
};

struct List_1409C1660
{
    void** pData;                           // 0x00
    unsigned long long nCount;              // 0x08
    char pad10[0x38 - 0x10];
};

struct Resources_1409C1660
{
    void* aTables[3];                       // 0x00
    void* aPayloads[3];                     // 0x18
    List_1409C1660 aLists[3];               // 0x30
    void* aObjects[3];                      // 0xD8
};

// Releases the three slots' table entries, payloads, listed payloads and objects, clearing each.
// 0x00000001409C1660
void sub_00000001409C1660(Resources_1409C1660* pResources)
{
    for (int i = 0; i < 3; ++i)
    {
        if (pResources->aTables[i])
        {
            ((Owner_1409010A0*)g_0000000141D0B978)->Add(pResources->aTables[i]);
            pResources->aTables[i] = nullptr;
        }
        if (pResources->aPayloads[i])
        {
            sub_0000000140A15F10((Registry_140A15F10*)g_0000000141D0C9E8, 2, pResources->aPayloads[i]);
            pResources->aPayloads[i] = nullptr;
        }
        List_1409C1660* pList = &pResources->aLists[i];
        void** p = pList->pData;
        void** pEnd = p + pList->nCount;
        for (; p != pEnd; ++p)
        {
            if (*p)
                sub_0000000140A15F10((Registry_140A15F10*)g_0000000141D0C9E8, 2, *p);
        }
        pList->nCount = 0;
        if (pResources->aObjects[i])
        {
            ((Releaser_1409C1660*)g_0000000141DEAF30)->Release(pResources->aObjects[i]);
            pResources->aObjects[i] = nullptr;
        }
    }
}
