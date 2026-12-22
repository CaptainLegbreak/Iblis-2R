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
struct Array_14005CE20;
struct View_1411014B0
{
    const char* pData;                              // 0x00
    unsigned long long nSize;                       // 0x08
};
void sub_000000014005CCC0(Array_14005CE20* pArray, unsigned long long nRequired);   // 0x000000014005CCC0
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct Region_1411014B0
{
    int n00;                                        // 0x00
    String_140035890 tName;                         // 0x08
    String_140035890 tKey;                          // 0x30
    String_140035890* pEntries;                     // 0x58
    unsigned long long nEntries;                    // 0x60
    unsigned long long nCapacity : 63;              // 0x68
    unsigned long long bNotOwned : 1;

    __forceinline void Grow()
    {
        if (nEntries == nCapacity)
            sub_000000014005CCC0((Array_14005CE20*)&pEntries, nCapacity + 1);
    }
    __forceinline void Add(const View_1411014B0& t)
    {
        Grow();
        sub_000000014005CDA0(&pEntries[nEntries], t.pData, t.nSize);
        ++nEntries;
    }
};
// The region the login owns.
struct Owner_141101D00
{
    Region_1411014B0* pRegion;                              // 0x00

    Owner_141101D00(Owner_141101D00&& t);
    ~Owner_141101D00()
    {
        Region_1411014B0* pOld = pRegion;
        if (pOld)
        {
            sub_0000000141101C00((D2Object141101C00Strc*)pOld);
            GetAllocator()->Free(pOld);
        }
    }
    Owner_141101D00& operator=(Owner_141101D00&& t);   // 0x0000000141101840
};
Owner_141101D00 sub_0000000141101D00();   // 0x0000000141101D00
struct Item_1411014B0
{
    char aUnknown00[0x58];
    const char* pText;                              // 0x58
    unsigned long long nTextSize;                   // 0x60
    char aUnknown68[0x470 - 0x68];

    __forceinline const View_1411014B0& View() const { return *(const View_1411014B0*)&pText; }
};
struct Items_1411014B0
{
    Item_1411014B0* pItems;                                 // 0x00
    unsigned long long nItems;                      // 0x08

    __forceinline const Item_1411014B0& operator[](unsigned long long i) const { return pItems[i]; }
};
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

    void sub_00000001411014B0(int nError, const Items_1411014B0& tItems);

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
// 0x00000001411014B0
void Owner_1410FFDD0::sub_00000001411014B0(int nError, const Items_1411014B0& tItems)
{
    if (nError != 0)
        return;
    tRegion = sub_0000000141101D00();
    for (unsigned long long i = 0; i < tItems.nItems; ++i)
    {
        tRegion.pRegion->Add(tItems[i].View());

    }
    nNext = 1;
    sub_0000000141100360(2, tRegion.pRegion->pEntries[0]);
}
