struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_140035890() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
    String_140035890(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    String_140035890(const String_140035890& t) { sub_000000014005CDA0(this, t.pData, t.nSize); }
    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Lock_141381390
{
    virtual void Slot0();
    virtual void Enter(int n);
    virtual void Leave();
};
struct Guard_141381390
{
    Lock_141381390* p;

    Guard_141381390(Lock_141381390* pLock) : p(pLock) { p->Enter(0); }
    ~Guard_141381390() { p->Leave(); }
};

struct String_140088E90
{
    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};
struct Address_141346120
{
    int nCode;                              // 0x00
    String_140035890 tText;                 // 0x08
    int n30;                                // 0x30
    unsigned short n34;                     // 0x34

    Address_141346120(const Address_141346120& t) : nCode(t.nCode), tText(t.tText), n30(t.n30), n34(t.n34) {}
    Address_141346120& operator=(Address_141346120&& t)
    {
        nCode = t.nCode;
        reinterpret_cast<String_140088E90&>(tText).MoveFrom(reinterpret_cast<String_140088E90&>(t.tText));
        n30 = t.n30;
        n34 = t.n34;
        return *this;
    }
};
struct Object_14139F360
{
    Address_141346120 Describe();   // 0x000000014139F360
    void sub_000000014139F170(Address_141346120 tAddress);   // 0x000000014139F170
};
struct SharedPtr_1404D4910
{
    Object_14139F360* pObject;              // 0x00
    void* pRep;                             // 0x08
};
void sub_00000001404D4910(SharedPtr_1404D4910* pThis);   // 0x00000001404D4910
struct Service_141381390
{
    char unk0x00[0x20];
    Lock_141381390* pLock;                 // 0x20
    char unk0x28[0x268 - 0x28];
    SharedPtr_1404D4910 tRelay;             // 0x268
    Address_141346120 tAddress;             // 0x278
    char unk0x2B0[0x418 - 0x2B0];
    unsigned short n418;                    // 0x418
};

// Leaves the relay, keeping the address that it had.
// 0x0000000141381390
void sub_0000000141381390(Service_141381390* pService)
{
    Guard_141381390 tGuard(pService->pLock);
    pService->n418 = 0;
    if (pService->tRelay.pObject)
    {
        pService->tAddress = pService->tRelay.pObject->Describe();
        Object_14139F360* pRelay = pService->tRelay.pObject;
        pRelay->sub_000000014139F170(pService->tAddress);
        sub_00000001404D4910(&pService->tRelay);
    }
}
