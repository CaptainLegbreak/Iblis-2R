#pragma pack(push, 4)
struct Page_140610970
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Open(unsigned long long nValue);
    char _unk0x08[0x50 - 0x08];
    bool bAvailable;                                 // 0x50
    char _unk0x51[0x544 - 0x51];
    unsigned long long nValue;                       // 0x544
};
#pragma pack(pop)

struct PageList_140610970
{
    char _unk0x00[0x58];
    Page_140610970** ppPages;                        // 0x58
    unsigned long long nCount;                       // 0x60
};

struct Owner_140610970
{
    char _unk0x00[0xD8];
    PageList_140610970* pPages;                      // 0xD8
};

inline Page_140610970* GetPage_140610970(PageList_140610970* pList, int nIndex)
{
    if (nIndex >= 0 && (unsigned long long)(unsigned int)nIndex < pList->nCount)
        return pList->ppPages[nIndex];
    return 0;
}

// Opens the page at the index, or the nearest available one before it.
// 0x0000000140610970
void sub_0000000140610970(Owner_140610970* pOwner, int nIndex)
{
    PageList_140610970* pList = pOwner->pPages;
    int i = nIndex >= 0 ? nIndex : 0;
    Page_140610970* pPage = GetPage_140610970(pList, i);
    while (i > 0)
    {
        if (!pPage)
            return;
        if (pPage->bAvailable)
            break;
        --i;
        pPage = GetPage_140610970(pList, i);
    }
    if (pPage)
        pPage->Open(pPage->nValue);
}
