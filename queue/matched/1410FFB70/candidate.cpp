// iblis: std:c++17
struct Function_14008F8C0;
struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
struct DefaultAllocator { const void* pVtbl; };
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
struct String_140035890
{
    char* pData;                                    // 0x00
    unsigned long long nSize;                       // 0x08
    unsigned long long nCapacity;                   // 0x10
    char aBuffer[16];                               // 0x18
};
struct D2Object141101C00Strc;
void sub_0000000141101C00(D2Object141101C00Strc* pObject);   // 0x0000000141101C00
struct Region_1410FFB70
{
    int n00;                                        // 0x00
    String_140035890 tName;                         // 0x08
    String_140035890 tKey;                          // 0x30
    String_140035890* pEntries;                     // 0x58
    unsigned long long nEntries;                    // 0x60
    unsigned long long nCapacity : 63;              // 0x68
    unsigned long long bNotOwned : 1;
};
// The region the login owns.
struct Owner_141101D00
{
    Region_1410FFB70* pRegion;                              // 0x00

    Owner_141101D00(Owner_141101D00&& t);
    ~Owner_141101D00()
    {
        Region_1410FFB70* pOld = pRegion;
        if (pOld)
        {
            sub_0000000141101C00((D2Object141101C00Strc*)pOld);
            GetAllocator()->Free(pOld);
        }
    }
    Owner_141101D00& operator=(Owner_141101D00&& t);   // 0x0000000141101840
};
Owner_141101D00 sub_0000000141101D00();   // 0x0000000141101D00
struct Owner_1410FFDD0;
void sub_00000001410FFDD0(Owner_1410FFDD0* pOwner, int nReason);   // 0x00000001410FFDD0
struct Param2_140069E00 { unsigned long long value; };
String_140035890* sub_0000000140069E00(String_140035890* pString, const char* pText, Param2_140069E00 nCount);   // 0x0000000140069E00
void* sub_00000001400BC830(void* pArray, const void* pFrom);   // 0x00000001400BC830
struct Listener_1410FFDD0
{
    virtual void* Destroy(unsigned int nFlags);
    virtual void Slot1();
    virtual void Slot2();
    virtual void ShowLegalForms(const Function_14008F8C0& tCallback);
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void LogIn(void* pRegion, bool bFirst, const void* pName, const Function_14008F8C0& tCallback);
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void SetState(int nFrom, int nTo);
    virtual void Slot12();
    virtual void LinkAccount(int nState);
};

struct Owner_1410FFDD0
{
    char unk0x00[0x30];
    void* pTarget;                                  // 0x30
    char unk0x38[0x10];
    Listener_1410FFDD0* pListener;                  // 0x48
    int nId;                                        // 0x50
    char unk0x54[0x80 - 0x54];
    Owner_141101D00 tRegion;                          // 0x80
    unsigned long long nNext;                       // 0x88

    void sub_0000000141100360(unsigned int nId, const String_140035890& tEntry);   // 0x0000000141100360

    void sub_0000000141100110(bool bMore, unsigned int nId);   // 0x0000000141100110
    void sub_00000001410FFB70(const Region_1410FFB70& tFrom);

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
// 0x00000001410FFB70
void Owner_1410FFDD0::sub_00000001410FFB70(const Region_1410FFB70& tFrom)
{
    if (tFrom.n00 != 0)
    {
        sub_00000001410FFDD0(this, 1);
        return;
    }
    if (tRegion.pRegion == nullptr)
        tRegion = sub_0000000141101D00();
    Region_1410FFB70* pRegion = tRegion.pRegion;
    pRegion->n00 = tFrom.n00;
    sub_0000000140069E00(&pRegion->tName, tFrom.tName.pData, Param2_140069E00{ tFrom.tName.nSize });
    sub_0000000140069E00(&pRegion->tKey, tFrom.tKey.pData, Param2_140069E00{ tFrom.tKey.nSize });
    sub_00000001400BC830(&pRegion->pEntries, &tFrom.pEntries);
    nNext = 0;
    SetState(4);
    pRegion = tRegion.pRegion;
    if (pRegion->nEntries == 0)
        sub_0000000141100110(false, 2);
    else
    {
        unsigned long long nAt = nNext;
        nNext = nAt + 1;
        sub_0000000141100360(2, pRegion->pEntries[nAt]);
    }
}
