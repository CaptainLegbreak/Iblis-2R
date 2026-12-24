// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_140088E90() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
    String_140088E90(const String_140088E90& t) { sub_000000014005CDA0(reinterpret_cast<String_140035890*>(this), t.pData, t.nSize); }
    ~String_140088E90()
    {
        if (nCapacity >= 0)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};
struct Kind_14137BEF0
{
    int n;                                  // 0x00

    Kind_14137BEF0() : n(0) {}
};
struct Tail_14137BEF0
{
    int n30;                                // 0x00
    unsigned short nPort;                   // 0x04

    Tail_14137BEF0() : n30(0), nPort(0) {}
};
struct Address_14137BEF0
{
    Kind_14137BEF0 tKind;                              // 0x00
    String_140088E90 tHost;                 // 0x08
    Tail_14137BEF0 tTail;                   // 0x30

    Address_14137BEF0& operator=(Address_14137BEF0&& t)
    {
        tKind = t.tKind;
        tHost.MoveFrom(t.tHost);
        tTail.n30 = t.tTail.n30;
        tTail.nPort = t.tTail.nPort;
        return *this;
    }
};
struct Lock_14137BEF0
{
    virtual void Slot0();
    virtual void Enter(int n);
    virtual void Leave();
};
struct Guard_14137BEF0
{
    Lock_14137BEF0* p;                              // 0x00

    Guard_14137BEF0(Lock_14137BEF0* pLock) : p(pLock) { p->Enter(0); }
    ~Guard_14137BEF0() { p->Leave(); }
};
struct Loop_14137BEF0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Cancel(void* pTimer);
};
struct Search_14137BEF0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Close(unsigned short nPort);
};
struct Next_14137BEF0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Start();
    virtual bool IsReady();
};
struct SharedPtr_1404D4910;
void sub_00000001404D4910(SharedPtr_1404D4910* pThis);   // 0x00000001404D4910
struct Tables_14139FDA0;
void sub_000000014139FDA0(Tables_14139FDA0* pThis);   // 0x000000014139FDA0
struct Table_1382790;
void sub_0000000141382790(Table_1382790* p);   // 0x0000000141382790
struct Element_141382AF0;
void sub_0000000141382AF0(Element_141382AF0* pFirst, Element_141382AF0* pLast);   // 0x0000000141382AF0
struct Owner_14137C150;
void sub_000000014137C150(Owner_14137C150* pThis);   // 0x000000014137C150
struct Item_14137BEF0
{
    char a00[0xA0];                         // 0x00
};
struct Items_14137BEF0
{
    Item_14137BEF0* pData;                          // 0x00
    unsigned long long nCount;              // 0x08

    void Clear()
    {
        sub_0000000141382AF0(reinterpret_cast<Element_141382AF0*>(pData), reinterpret_cast<Element_141382AF0*>(pData + nCount));
        nCount = 0;
    }
};
struct Session_14137BEF0
{
    char a000[0x20];
    Lock_14137BEF0* pLock;                          // 0x020
    Loop_14137BEF0* pLoop;                          // 0x028
    char a030[0x10];
    Search_14137BEF0* pSearch;                      // 0x040
    char a048[0x190 - 0x48];
    Tables_14139FDA0* pTables;              // 0x190
    char a198[8];
    char aTable1A0[0xA0];                   // 0x1A0
    bool b240;                              // 0x240
    bool b241;                              // 0x241
    char a242[6];
    Next_14137BEF0* pNext;                          // 0x248
    char a250[0x18];
    char tShared268[0x10];                  // 0x268
    Address_14137BEF0 tAddress278;                  // 0x278
    Address_14137BEF0 tAddress2B0;                  // 0x2B0
    void* pTimer2E8;                        // 0x2E8
    void* pTimer2F0;                        // 0x2F0
    char a2F8[0x10];
    void* pTimer308;                        // 0x308
    char a310[0x378 - 0x310];
    char aTable378[0x48];                   // 0x378
    Items_14137BEF0 tItems;                         // 0x3C0
    char a3D0[8];
    bool b3D8;                              // 0x3D8

    void Reset();
};

// Under the lock: drops the timers, addresses and tables of a search that ended, then starts the next one.
// 0x000000014137BEF0
void Session_14137BEF0::Reset()
{
    Guard_14137BEF0 tGuard(pLock);
    pLoop->Cancel(pTimer2F0);
    pTimer2F0 = nullptr;
    b240 = false;
    b241 = true;
    pLoop->Cancel(pTimer2E8);
    pTimer2E8 = nullptr;
    sub_00000001404D4910(reinterpret_cast<SharedPtr_1404D4910*>(tShared268));
    tAddress278 = Address_14137BEF0();
    sub_000000014139FDA0(pTables);
    sub_0000000141382790(reinterpret_cast<Table_1382790*>(aTable1A0));
    tItems.Clear();
    b3D8 = false;
    if (tAddress2B0.tKind.n == 2)
        pSearch->Close(tAddress2B0.tTail.nPort);
    tAddress2B0 = Address_14137BEF0();
    sub_0000000141382790(reinterpret_cast<Table_1382790*>(aTable378));
    pLoop->Cancel(pTimer308);
    pTimer308 = nullptr;
    if (pNext && pNext->IsReady())
        pNext->Start();
    else
        sub_000000014137C150(reinterpret_cast<Owner_14137C150*>(this));
}
