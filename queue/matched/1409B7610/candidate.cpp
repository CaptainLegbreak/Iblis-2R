template <class T> struct OneMember { T v; };
struct Entry_1409B7610
{
    unsigned int nKey;      // 0x00
    unsigned char bFlag;    // 0x04
    unsigned char pad05[0x23];
};

struct Table_1409B7610
{
    unsigned char pad00[0x30];
    Entry_1409B7610* pEntries;   // 0x30
    unsigned int nCount;         // 0x38
};

static inline Entry_1409B7610* FindEntry(unsigned int nKey, Table_1409B7610* pTable)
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

struct Arg1_1409B7610
{
    unsigned char pad00[0x20];
    Table_1409B7610* pTable;   // 0x20
};

struct Obj_1409B7610
{
    virtual void VFunc00();
    virtual void VFunc08();
    virtual void VFunc10();
    virtual void VFunc18();
    virtual void VFunc20();
    virtual void VFunc28();
    virtual void VFunc30();
    virtual void VFunc38(Arg1_1409B7610* pArg1, void* pArg2);

    unsigned char pad08[0x8C];
    bool bFlag94;   // 0x94
};

extern unsigned int g_0000000141E53498;   // 0x0000000141E53498
void sub_00000001409B3B70(Obj_1409B7610* pThis, Arg1_1409B7610* pArg1, void* pArg2);   // 0x00000001409B3B70

// 0x00000001409B7610
void sub_00000001409B7610(Obj_1409B7610* pThis, Arg1_1409B7610* pArg1, void* pArg2)
{
    sub_00000001409B3B70(pThis, pArg1, pArg2);
    pThis->VFunc38(pArg1, pArg2);
    OneMember<unsigned int> nKey = { g_0000000141E53498 };
    Table_1409B7610* pTable = pArg1->pTable;
    Entry_1409B7610* pEntry = nullptr;
    for (unsigned int i = 0; i < pTable->nCount; ++i)
    {
        Entry_1409B7610* pCur = &pTable->pEntries[i];
        if (nKey.v == pCur->nKey)
        {
            pEntry = pCur;
            break;
        }
    }
    Entry_1409B7610* const& pFound = pEntry;
    pThis->bFlag94 = (pFound && pFound->bFlag != 0);
    pThis->VFunc20();
}
