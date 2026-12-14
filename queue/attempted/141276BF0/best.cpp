// Clears the message: empties the three repeated fields, resets the count and the has-bits, then clears the unknown fields.
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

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

struct UnknownField_141276BF0
{
    long long a[2];
};
void sub_0000000140A7D770(UnknownField_141276BF0* pField);   // 0x0000000140A7D770

struct UnknownSet_141276BF0
{
    UnknownField_141276BF0* pFields;   // 0x00
    unsigned long long nCount;         // 0x08
};

inline void ClearUnknown_141276BF0(UnknownSet_141276BF0*& rpUnknown)
{
    if (rpUnknown)
    {
        for (int i = 0; i < rpUnknown->nCount; ++i)
            sub_0000000140A7D770(&rpUnknown->pFields[i]);
        rpUnknown->nCount = 0;
    }
}

struct Message_0000000141276BF0
{
    void* pVtbl;                         // 0x00
    UnknownSet_141276BF0* pUnknown;      // 0x08
    unsigned int aHasBits[1];            // 0x10
    char unk0x14[0x0C];
    int n20;                             // 0x20
    char unk0x24[0x0C];
    List_1407245B0 list30;               // 0x30
    char unk0x40[0x08];
    List_1407245B0 list48;               // 0x48
    char unk0x58[0x08];
    List_1407245B0 list60;               // 0x60
};

// 0x0000000141276BF0
void sub_0000000141276BF0(Message_0000000141276BF0* pThis)
{
    pThis->n20 = 0;
    sub_00000001407245B0(&pThis->list30);
    sub_00000001407245B0(&pThis->list48);
    sub_00000001407245B0(&pThis->list60);
    memset(pThis->aHasBits, 0, sizeof(pThis->aHasBits));
    ClearUnknown_141276BF0(pThis->pUnknown);
}
