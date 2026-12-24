struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_1400357E0() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
    String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    String_1400357E0(const String_1400357E0& t) { sub_000000014005CDB0(this, t.pData, t.nSize); }
    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Lock_1412F2B40
{
    virtual void Slot0();
    virtual void Enter(int n);
    virtual void Leave();
};
struct Guard_1412F2B40
{
    Lock_1412F2B40* p;

    Guard_1412F2B40(Lock_1412F2B40* pLock) : p(pLock) { p->Enter(0); }
    ~Guard_1412F2B40() { p->Leave(); }
};

struct String_14007A040
{
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};
struct Address_1412BF430
{
    int nCode;                              // 0x00
    String_1400357E0 tText;                 // 0x08
    int n30;                                // 0x30
    unsigned short n34;                     // 0x34

    Address_1412BF430(const Address_1412BF430& t) : nCode(t.nCode), tText(t.tText), n30(t.n30), n34(t.n34) {}
    Address_1412BF430& operator=(Address_1412BF430&& t)
    {
        nCode = t.nCode;
        reinterpret_cast<String_14007A040&>(tText).MoveFrom(reinterpret_cast<String_14007A040&>(t.tText));
        n30 = t.n30;
        n34 = t.n34;
        return *this;
    }
};
struct Object_141310500
{
    Address_1412BF430 Describe();   // 0x0000000141310500
    void sub_0000000141310310(Address_1412BF430 tAddress);   // 0x0000000141310310
};
struct SharedPtr_1404881F0
{
    Object_141310500* pObject;              // 0x00
    void* pRep;                             // 0x08
};
void sub_00000001404881F0(SharedPtr_1404881F0* pThis);   // 0x00000001404881F0
struct Service_1412F2B40
{
    char unk0x00[0x20];
    Lock_1412F2B40* pLock;                 // 0x20
    char unk0x28[0x268 - 0x28];
    SharedPtr_1404881F0 tRelay;             // 0x268
    Address_1412BF430 tAddress;             // 0x278
    char unk0x2B0[0x418 - 0x2B0];
    unsigned short n418;                    // 0x418
};

// Leaves the relay, keeping the address that it had.
// 0x00000001412F2B40
void sub_00000001412F2B40(Service_1412F2B40* pService)
{
    Guard_1412F2B40 tGuard(pService->pLock);
    pService->n418 = 0;
    if (pService->tRelay.pObject)
    {
        pService->tAddress = pService->tRelay.pObject->Describe();
        Object_141310500* pRelay = pService->tRelay.pObject;
        pRelay->sub_0000000141310310(pService->tAddress);
        sub_00000001404881F0(&pService->tRelay);
    }
}
