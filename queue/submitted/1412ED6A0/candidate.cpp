// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_14007A040() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
    String_14007A040(const String_14007A040& t) { sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(this), t.pData, t.nSize); }
    ~String_14007A040()
    {
        if (nCapacity >= 0)
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};
struct Kind_1412ED6A0
{
    int n;                                  // 0x00

    Kind_1412ED6A0() : n(0) {}
};
struct Tail_1412ED6A0
{
    int n30;                                // 0x00
    unsigned short nPort;                   // 0x04

    Tail_1412ED6A0() : n30(0), nPort(0) {}
};
struct Address_1412ED6A0
{
    Kind_1412ED6A0 tKind;                              // 0x00
    String_14007A040 tHost;                 // 0x08
    Tail_1412ED6A0 tTail;                   // 0x30

    Address_1412ED6A0& operator=(Address_1412ED6A0&& t)
    {
        tKind = t.tKind;
        tHost.MoveFrom(t.tHost);
        tTail.n30 = t.tTail.n30;
        tTail.nPort = t.tTail.nPort;
        return *this;
    }
};
struct Lock_1412ED6A0
{
    virtual void Slot0();
    virtual void Enter(int n);
    virtual void Leave();
};
struct Guard_1412ED6A0
{
    Lock_1412ED6A0* p;                              // 0x00

    Guard_1412ED6A0(Lock_1412ED6A0* pLock) : p(pLock) { p->Enter(0); }
    ~Guard_1412ED6A0() { p->Leave(); }
};
struct Loop_1412ED6A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Cancel(void* pTimer);
};
struct Search_1412ED6A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Close(unsigned short nPort);
};
struct Next_1412ED6A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Start();
    virtual bool IsReady();
};
struct SharedPtr_1404881F0;
void sub_00000001404881F0(SharedPtr_1404881F0* pThis);   // 0x00000001404881F0
struct Tables_141310F40;
void sub_0000000141310F40(Tables_141310F40* pThis);   // 0x0000000141310F40
struct Table_1382790;
void sub_00000001412F3F40(Table_1382790* p);   // 0x00000001412F3F40
struct Element_1412F4300;
void sub_00000001412F4300(Element_1412F4300* pFirst, Element_1412F4300* pLast);   // 0x00000001412F4300
struct Owner_1412ED900;
void sub_00000001412ED900(Owner_1412ED900* pThis);   // 0x00000001412ED900
struct Item_1412ED6A0
{
    char a00[0xA0];                         // 0x00
};
struct Items_1412ED6A0
{
    Item_1412ED6A0* pData;                          // 0x00
    unsigned long long nCount;              // 0x08

    void Clear()
    {
        sub_00000001412F4300(reinterpret_cast<Element_1412F4300*>(pData), reinterpret_cast<Element_1412F4300*>(pData + nCount));
        nCount = 0;
    }
};
struct Session_1412ED6A0
{
    char a000[0x20];
    Lock_1412ED6A0* pLock;                          // 0x020
    Loop_1412ED6A0* pLoop;                          // 0x028
    char a030[0x10];
    Search_1412ED6A0* pSearch;                      // 0x040
    char a048[0x190 - 0x48];
    Tables_141310F40* pTables;              // 0x190
    char a198[8];
    char aTable1A0[0xA8];                   // 0x1A0
    bool b240;                              // 0x248
    bool b241;                              // 0x249
    char a242[6];
    Next_1412ED6A0* pNext;                          // 0x250
    char a250[0x18];
    char tShared268[0x10];                  // 0x270
    Address_1412ED6A0 tAddress278;                  // 0x280
    Address_1412ED6A0 tAddress2B0;                  // 0x2B8
    void* pTimer2E8;                        // 0x2F0
    void* pTimer2F0;                        // 0x2F8
    char a2F8[0x10];
    void* pTimer308;                        // 0x310
    char a310[0x380 - 0x318];
    char aTable378[0x48];                   // 0x380
    Items_1412ED6A0 tItems;                         // 0x3C8
    char a3D0[8];
    bool b3D8;                              // 0x3E0

    void Reset();
};

// Under the lock: drops the timers, addresses and tables of a search that ended, then starts the next one.
// 0x00000001412ED6A0
void Session_1412ED6A0::Reset()
{
    Guard_1412ED6A0 tGuard(pLock);
    pLoop->Cancel(pTimer2F0);
    pTimer2F0 = nullptr;
    b240 = false;
    b241 = true;
    pLoop->Cancel(pTimer2E8);
    pTimer2E8 = nullptr;
    sub_00000001404881F0(reinterpret_cast<SharedPtr_1404881F0*>(tShared268));
    tAddress278 = Address_1412ED6A0();
    sub_0000000141310F40(pTables);
    sub_00000001412F3F40(reinterpret_cast<Table_1382790*>(aTable1A0));
    tItems.Clear();
    b3D8 = false;
    if (tAddress2B0.tKind.n == 2)
        pSearch->Close(tAddress2B0.tTail.nPort);
    tAddress2B0 = Address_1412ED6A0();
    sub_00000001412F3F40(reinterpret_cast<Table_1382790*>(aTable378));
    pLoop->Cancel(pTimer308);
    pTimer308 = nullptr;
    if (pNext && pNext->IsReady())
        pNext->Start();
    else
        sub_00000001412ED900(reinterpret_cast<Owner_1412ED900*>(this));
}
