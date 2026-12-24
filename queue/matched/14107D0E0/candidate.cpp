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
struct Array_14005CE30;
struct View_14107D0E0
{
    const char* pData;                              // 0x00
    unsigned long long nSize;                       // 0x08
};
void sub_000000014005CCD0(Array_14005CE30* pArray, unsigned long long nRequired);   // 0x000000014005CCD0
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct Region_14107D0E0
{
    int n00;                                        // 0x00
    String_1400357E0 tName;                         // 0x08
    String_1400357E0 tKey;                          // 0x30
    String_1400357E0* pEntries;                     // 0x58
    unsigned long long nEntries;                    // 0x60
    unsigned long long nCapacity : 63;              // 0x68
    unsigned long long bNotOwned : 1;

    __forceinline void Grow()
    {
        if (nEntries == nCapacity)
            sub_000000014005CCD0((Array_14005CE30*)&pEntries, nCapacity + 1);
    }
    __forceinline void Add(const View_14107D0E0& t)
    {
        Grow();
        sub_000000014005CDB0(&pEntries[nEntries], t.pData, t.nSize);
        ++nEntries;
    }
};
// The region the login owns.
struct Owner_14107D940
{
    Region_14107D0E0* pRegion;                              // 0x00

    Owner_14107D940(Owner_14107D940&& t);
    ~Owner_14107D940()
    {
        Region_14107D0E0* pOld = pRegion;
        if (pOld)
        {
            sub_000000014107D840((D2Object14107D840Strc*)pOld);
            GetAllocator()->Free(pOld);
        }
    }
    Owner_14107D940& operator=(Owner_14107D940&& t);   // 0x000000014107D470
};
Owner_14107D940 sub_000000014107D940();   // 0x000000014107D940
struct Item_14107D0E0
{
    char aUnknown00[0x58];
    const char* pText;                              // 0x58
    unsigned long long nTextSize;                   // 0x60
    char aUnknown68[0x470 - 0x68];

    __forceinline const View_14107D0E0& View() const { return *(const View_14107D0E0*)&pText; }
};
struct Items_14107D0E0
{
    Item_14107D0E0* pItems;                                 // 0x00
    unsigned long long nItems;                      // 0x08

    __forceinline const Item_14107D0E0& operator[](unsigned long long i) const { return pItems[i]; }
};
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

    void sub_000000014107D0E0(int nError, const Items_14107D0E0& tItems);

    __forceinline void SetState(int nTo)
    {
        if (pListener != nullptr)
        {
            pListener->SetState(nId, nTo);
            nId = nTo;
        }
    }
};

// The list of regions came: makes a region with an entry for each item and tries the first.
// 0x000000014107D0E0
void Owner_14107B820::sub_000000014107D0E0(int nError, const Items_14107D0E0& tItems)
{
    if (nError != 0)
        return;
    tRegion = sub_000000014107D940();
    for (unsigned long long i = 0; i < tItems.nItems; ++i)
    {
        tRegion.pRegion->Add(tItems[i].View());

    }
    nNext = 1;
    sub_000000014107BF90(2, tRegion.pRegion->pEntries[0]);
}
