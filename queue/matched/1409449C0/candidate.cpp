template <class T> struct OneMember { T v; };
struct Entry_1409449C0
{
    unsigned int nKey;      // 0x00
    unsigned char bFlag;    // 0x04
    unsigned char pad05[0x23];
};

struct Table_1409449C0
{
    unsigned char pad00[0x30];
    Entry_1409449C0* pEntries;   // 0x30
    unsigned int nCount;         // 0x38
};

static inline Entry_1409449C0* FindEntry(unsigned int nKey, Table_1409449C0* pTable)
{
    for (unsigned int i = 0; i < pTable->nCount; ++i)
    {
        if (nKey == pTable->pEntries[i].nKey)
        {
            return &pTable->pEntries[i];
        }
    }
    return nullptr;
}

struct Arg1_1409449C0
{
    unsigned char pad00[0x20];
    Table_1409449C0* pTable;   // 0x20
};

struct Obj_1409449C0
{
    virtual void VFunc00();
    virtual void VFunc08();
    virtual void VFunc10();
    virtual void VFunc18();
    virtual void VFunc20();
    virtual void VFunc28();
    virtual void VFunc30();
    virtual void VFunc38(Arg1_1409449C0* pArg1, void* pArg2);

    unsigned char pad08[0x8C];
    bool bFlag94;   // 0x94
};

extern unsigned int g_0000000141D641E8;   // 0x0000000141D641E8
void sub_0000000140940F20(Obj_1409449C0* pThis, Arg1_1409449C0* pArg1, void* pArg2);   // 0x0000000140940F20

// 0x00000001409449C0
void sub_00000001409449C0(Obj_1409449C0* pThis, Arg1_1409449C0* pArg1, void* pArg2)
{
    sub_0000000140940F20(pThis, pArg1, pArg2);
    pThis->VFunc38(pArg1, pArg2);
    OneMember<unsigned int> nKey = { g_0000000141D641E8 };
    Table_1409449C0* pTable = pArg1->pTable;
    Entry_1409449C0* pEntry = nullptr;
    for (unsigned int i = 0; i < pTable->nCount; ++i)
    {
        Entry_1409449C0* pCur = &pTable->pEntries[i];
        if (nKey.v == pCur->nKey)
        {
            pEntry = pCur;
            break;
        }
    }
    Entry_1409449C0* const& pFound = pEntry;
    pThis->bFlag94 = (pFound && pFound->bFlag != 0);
    pThis->VFunc20();
}
