// 0x000000014151C300: clears a generated message: two plain fields under has-bits 0x2/0x8, both repeated fields, the has-bits and the unknown fields.

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct String_14151C300
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08

    void Clear()
    {
        pData[0] = '\0';
        nSize = 0;
    }
};

struct Item_14151C300
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Clear();
};

struct ItemList_14151C300
{
    Item_14151C300** ppItems;               // 0x00
    int nCount;                             // 0x08
    int nUnk0C;

    void Clear()
    {
        for (int i = 0; i < nCount; i++)
            ppItems[i]->Clear();
        nCount = 0;
    }
};

struct List_1407245B0
{
    void** ppItems;                         // 0x00
    int nCount;                             // 0x08
    int nUnk0C;                             // 0x0C
    int nUnk10;                             // 0x10
};
void sub_00000001407245B0(List_1407245B0* pThis);   // 0x00000001407245B0

struct Message_14151C300
{
    void* pVtbl;                            // 0x00
    String_14151C300 text;                  // 0x08
    char unk0x18[0x30 - 0x18];
    unsigned int nFlags;                    // 0x30
    char unk0x34[0x38 - 0x34];
    ItemList_14151C300 tItems;              // 0x38
    char unk0x48[0x50 - 0x48];
    long long nValue;                       // 0x50
    List_1407245B0 tRepeated;               // 0x58
    int nOther;                             // 0x70
};

// 0x000000014151C300
void sub_000000014151C300(Message_14151C300* pMessage)
{
    if (pMessage->nFlags & 0xA)
    {
        pMessage->nValue = 0;
        pMessage->nOther = 0;
    }
    pMessage->tItems.Clear();
    sub_00000001407245B0(&pMessage->tRepeated);
    memset(&pMessage->nFlags, 0, sizeof(pMessage->nFlags));
    pMessage->text.Clear();
}
