// iblis: std:c++17
struct Function_14007FF80;
struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern const char g_000000014169B820[];   // 0x000000014169B820
struct DefaultAllocator { const void* pVtbl; };
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
struct String_1400357E0
{
    char* pData;                                    // 0x00
    unsigned long long nSize;                       // 0x08
    unsigned long long nCapacity;                   // 0x10
    char aBuffer[16];                               // 0x18
};
struct D2Object14107D840Strc;
void sub_000000014107D840(D2Object14107D840Strc* pObject);   // 0x000000014107D840
struct Region_14107B5C0
{
    int n00;                                        // 0x00
    String_1400357E0 tName;                         // 0x08
    String_1400357E0 tKey;                          // 0x30
    String_1400357E0* pEntries;                     // 0x58
    unsigned long long nEntries;                    // 0x60
    unsigned long long nCapacity : 63;              // 0x68
    unsigned long long bNotOwned : 1;
};
// The region the login owns.
struct Owner_14107D940
{
    Region_14107B5C0* pRegion;                              // 0x00

    Owner_14107D940(Owner_14107D940&& t);
    ~Owner_14107D940()
    {
        Region_14107B5C0* pOld = pRegion;
        if (pOld)
        {
            sub_000000014107D840((D2Object14107D840Strc*)pOld);
            GetAllocator()->Free(pOld);
        }
    }
    Owner_14107D940& operator=(Owner_14107D940&& t);   // 0x000000014107D470
};
Owner_14107D940 sub_000000014107D940();   // 0x000000014107D940
struct Owner_14107B820;
void sub_000000014107B820(Owner_14107B820* pOwner, int nReason);   // 0x000000014107B820
struct Param2_1400648B0 { unsigned long long value; };
String_1400357E0* sub_00000001400648B0(String_1400357E0* pString, const char* pText, Param2_1400648B0 nCount);   // 0x00000001400648B0
void* sub_00000001400A58C0(void* pArray, const void* pFrom);   // 0x00000001400A58C0
struct Listener_14107B820
{
    virtual void* Destroy(unsigned int nFlags);
    virtual void Slot1();
    virtual void Slot2();
    virtual void ShowLegalForms(const Function_14007FF80& tCallback);
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void LogIn(void* pRegion, bool bFirst, const void* pName, const Function_14007FF80& tCallback);
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void SetState(int nFrom, int nTo);
    virtual void Slot12();
    virtual void LinkAccount(int nState);
};

struct Owner_14107B820
{
    char unk0x00[0x30];
    void* pTarget;                                  // 0x30
    char unk0x38[0x10];
    Listener_14107B820* pListener;                  // 0x48
    int nId;                                        // 0x50
    char unk0x54[0x80 - 0x54];
    Owner_14107D940 tRegion;                          // 0x80
    unsigned long long nNext;                       // 0x88

    void sub_000000014107BF90(unsigned int nId, const String_1400357E0& tEntry);   // 0x000000014107BF90

    void sub_000000014107BD40(bool bMore, unsigned int nId);   // 0x000000014107BD40
    void sub_000000014107B5C0(const Region_14107B5C0& tFrom);

    __forceinline void SetState(int nTo)
    {
        if (pListener != nullptr)
        {
            pListener->SetState(nId, nTo);
            nId = nTo;
        }
    }
};

// Takes a copy of the region (state 4) and tries its first entry, or starts the login when it has none; a region with an
// error ends the login with reason 1.
// 0x000000014107B5C0
void Owner_14107B820::sub_000000014107B5C0(const Region_14107B5C0& tFrom)
{
    if (tFrom.n00 != 0)
    {
        sub_000000014107B820(this, 1);
        return;
    }
    if (tRegion.pRegion == nullptr)
        tRegion = sub_000000014107D940();
    Region_14107B5C0* pRegion = tRegion.pRegion;
    pRegion->n00 = tFrom.n00;
    sub_00000001400648B0(&pRegion->tName, tFrom.tName.pData, Param2_1400648B0{ tFrom.tName.nSize });
    sub_00000001400648B0(&pRegion->tKey, tFrom.tKey.pData, Param2_1400648B0{ tFrom.tKey.nSize });
    sub_00000001400A58C0(&pRegion->pEntries, &tFrom.pEntries);
    nNext = 0;
    SetState(4);
    pRegion = tRegion.pRegion;
    if (pRegion->nEntries == 0)
        sub_000000014107BD40(false, 2);
    else
    {
        unsigned long long nAt = nNext;
        nNext = nAt + 1;
        sub_000000014107BF90(2, pRegion->pEntries[nAt]);
    }
}
