// Clears the message: when either field is set, clears the sub-message if it exists and zeroes the count, empties the
// repeated field, drops the has-bits, then clears the unknown fields.
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct UnknownField_1412AE590
{
    long long a[2];
};
void sub_0000000140A7D770(UnknownField_1412AE590* pField);   // 0x0000000140A7D770

struct UnknownSet_1412AE590
{
    UnknownField_1412AE590* pFields;   // 0x00
    unsigned long long nCount;         // 0x08
};

void sub_0000000140754770(void* pSub);   // 0x0000000140754770

struct Item_1407245B0
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Reset();
};

struct List_1407245B0
{
    Item_1407245B0** ppItems;   // 0x00
    int nCount;                 // 0x08
};
void sub_00000001407245B0(List_1407245B0* pThis);   // 0x00000001407245B0

inline void ClearUnknown_1412AE590(UnknownSet_1412AE590*& rpUnknown)
{
    if (rpUnknown)
    {
        for (int i = 0; i < rpUnknown->nCount; ++i)
            sub_0000000140A7D770(&rpUnknown->pFields[i]);
        rpUnknown->nCount = 0;
    }
}

struct Message_00000001412AE590
{
    void* pVtbl;                         // 0x00
    UnknownSet_1412AE590* pUnknown;      // 0x08
    unsigned int aHasBits[1];            // 0x10
    char unk0x14[0x04];
    void* pSub;                          // 0x18
    List_1407245B0 list20;               // 0x20
    char unk0x30[0x08];
    int n38;                             // 0x38
};

// 0x00000001412AE590
void sub_00000001412AE590(Message_00000001412AE590* pThis)
{
    if (pThis->aHasBits[0] & 5)
    {
        if ((pThis->aHasBits[0] & 1) && pThis->pSub)
            sub_0000000140754770(pThis->pSub);
        pThis->n38 = 0;
    }
    sub_00000001407245B0(&pThis->list20);
    memset(pThis->aHasBits, 0, sizeof(pThis->aHasBits));
    ClearUnknown_1412AE590(pThis->pUnknown);
}
