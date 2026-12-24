// 0x000000014130FF40

struct Entry_14130FF40
{
    char unk0x00[0x30];
    int nKind;   // 3 picks the first handler
    char unk0x34[0x88 - 0x34];
};

struct List_14130FF40
{
    char unk0x00[0x2C];
    int nCount;
    Entry_14130FF40* pEntries;
};

// 16 bytes, returned through a caller temp; the second word is not read here.
struct ListRef_14130FF40
{
    List_14130FF40* pList;
    void* pExtra;
};

struct Source_14130FF40
{
    virtual void v00() = 0; virtual void v08() = 0; virtual void v10() = 0; virtual void v18() = 0;
    virtual void v20() = 0; virtual void v28() = 0; virtual void v30() = 0; virtual void v38() = 0;
    virtual void v40() = 0; virtual void v48() = 0; virtual void v50() = 0; virtual void v58() = 0;
    virtual void v60() = 0; virtual void v68() = 0; virtual void v70() = 0; virtual void v78() = 0;
    virtual void v80() = 0;
    virtual void* GetContext() = 0;              // +0x88
    virtual ListRef_14130FF40 GetList() = 0;     // +0x90
};

struct Owner_14130FF40
{
    char unk0x00[0x08];
    unsigned char nType;   // 7 = handled here
};

void sub_000000014130F360(Source_14130FF40* pSource, void* pContext, Entry_14130FF40* pEntry, Owner_14130FF40* pOwner, bool bFlag);   // 0x000000014130F360
void sub_000000014130F910(Source_14130FF40* pSource, void* pContext, Entry_14130FF40* pEntry, Owner_14130FF40* pOwner, bool bFlag);   // 0x000000014130F910

// Runs the matching handler on every entry of the source's list when the owner is type 7.
// 0x000000014130FF40
void sub_000000014130FF40(Owner_14130FF40* pOwner, Source_14130FF40* pSource, bool bFlag)
{
    if (pOwner->nType != 7)
        return;
    void* pContext = pSource->GetContext();
    List_14130FF40* pList = pSource->GetList().pList;
    for (int i = 0; i < pList->nCount; ++i)
    {
        Entry_14130FF40* pEntry = &pList->pEntries[i];
        if (pEntry->nKind == 3)
            sub_000000014130F360(pSource, pContext, pEntry, pOwner, bFlag);
        else
            sub_000000014130F910(pSource, pContext, pEntry, pOwner, bFlag);
    }
}
