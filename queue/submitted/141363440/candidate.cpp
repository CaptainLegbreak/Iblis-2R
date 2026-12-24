// iblis: std:c++17
#include <new>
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
void sub_0000000141363050(String_140035890* pOut, void* pAddress);   // 0x0000000141363050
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
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
    explicit String_140035890(void* pAddress) { sub_0000000141363050(this, pAddress); }
    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0
unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Target_141363440
{
    virtual void Destroy(int nFlags);
    virtual void Call();
};
// A callable kept inline, its vtable first, or on the heap behind a pointer whose lowest bit is set.
struct Callback_141363440
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long aWords[5];       // 0x00
    };

    Target_141363440* Get() const
    {
        return bHeap ? reinterpret_cast<Target_141363440*>(aWords[0] & ~1ull) : reinterpret_cast<Target_141363440*>(const_cast<Callback_141363440*>(this));
    }
    void Reset()
    {
        if (Target_141363440* p = Get())
        {
            p->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
    bool IsEmpty() const { return (*reinterpret_cast<const unsigned char*>(aWords) & 1) && !(aWords[0] & ~1ull); }
    Callback_141363440() {}
    Callback_141363440(const Callback_141363440& t)
    {
        aWords[0] = 1;
        sub_00000001400781C0(reinterpret_cast<Storage_1400781C0*>(this), reinterpret_cast<Storage_1400781C0*>(const_cast<Callback_141363440*>(&t)));
    }
    Callback_141363440(Callback_141363440&& t)
    {
        sub_000000014008F8C0(aWords, t.aWords);
    }
    ~Callback_141363440() { Reset(); }
    Callback_141363440& operator=(const Callback_141363440& t)
    {
        if (&t != this)
        {
            Reset();
            sub_00000001400781C0(reinterpret_cast<Storage_1400781C0*>(this), reinterpret_cast<Storage_1400781C0*>(const_cast<Callback_141363440*>(&t)));
        }
        return *this;
    }
};
struct ImplBase_141363440
{
    virtual void DeletingDestructor();   // 0x0000000140322CB0
};
struct Closure_141363440;
struct Bound_141363440
{
    Closure_141363440* pClosure;           // 0x00
};
struct Impl_141363440 : ImplBase_141363440, Bound_141363440
{
    Impl_141363440(const Bound_141363440& t) : Bound_141363440(t) {}
    void DeletingDestructor() override;   // 0x000000014005F330
};
struct Callback2_141363440 : Callback_141363440
{
    Callback2_141363440(const Bound_141363440& t) { ::new ((void*)aWords) Impl_141363440(t); }
};
struct String_140088E90
{
    void* p00;                              // 0x00
    char a[0x20];                           // 0x08

    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
    String_140088E90& operator=(String_140088E90&& t) { MoveFrom(t); return *this; }
};
struct Object_141360D90;
void sub_0000000141360D90(Object_141360D90* pMember);   // 0x0000000141360D90
struct ISource_141360720;
struct Source_141363440
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void* GetAddress();
};
struct Snapshot_141360720
{
    const void* pVtbl;                      // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    int n28;                                // 0x28
    String_140088E90 s30;                   // 0x30
    String_140088E90 s58;                   // 0x58
    String_140088E90 s80;                   // 0x80
    String_140088E90 sA8;                   // 0xA8
    String_140088E90 sD0;                   // 0xD0
    String_140088E90 sF8;                   // 0xF8

    Snapshot_141360720(ISource_141360720* pSource);   // 0x0000000141360720
    ~Snapshot_141360720() { sub_0000000141360D90(reinterpret_cast<Object_141360D90*>(this)); }
    Snapshot_141360720& operator=(Snapshot_141360720&& t)
    {
        p08 = t.p08;
        p10 = t.p10;
        p18 = t.p18;
        p20 = t.p20;
        n28 = t.n28;
        s30 = static_cast<String_140088E90&&>(t.s30);
        s58 = static_cast<String_140088E90&&>(t.s58);
        s80 = static_cast<String_140088E90&&>(t.s80);
        sA8 = static_cast<String_140088E90&&>(t.sA8);
        sD0 = static_cast<String_140088E90&&>(t.sD0);
        sF8 = static_cast<String_140088E90&&>(t.sF8);
        return *this;
    }
};
void sub_0000000141350C40(void* a0);   // 0x0000000141350C40
struct Timers_141363440
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Cancel(unsigned long long nTimer);
};
struct Client_141363440
{
    char unk0x000[0x130];
    String_140035890 tAddress;              // 0x130
    char unk0x158[0x198 - 0x158];
    Timers_141363440* pTimers;             // 0x198
    char unk0x1A0[0x2A0 - 0x1A0];
    Callback_141363440 tOnState;           // 0x2A0
    char unk0x2C8[0x10];
    unsigned long long nTimer;              // 0x2D8
    int nState;                             // 0x2E0

    void Connect(const String_140035890& t, const Callback_141363440& tCallback)
    {
        nState = 2;
        tAddress.assign(t.pData, t.nSize);
        tOnState = tCallback;
        if (nTimer)
        {
            pTimers->Cancel(nTimer);
            nTimer = 0;
        }
        sub_0000000141350C40(this);
    }
};
struct Closure_141363440
{
    char unk0x00[0x28];
    Client_141363440* pClient;             // 0x28
    char unk0x30[0x68];
    Snapshot_141360720 tSnapshot;           // 0x98
};

// Keeps what the source says, and connects the client to the address in it.
// 0x0000000141363440
void sub_0000000141363440(Closure_141363440* pClosure, ISource_141360720* pSource)
{
    Closure_141363440& tClosure = *pClosure;
    tClosure.tSnapshot = Snapshot_141360720(pSource);
    String_140035890 tAddress(reinterpret_cast<Source_141363440&>(tClosure.tSnapshot).GetAddress());
    tClosure.pClient->Connect(tAddress, Callback2_141363440(Bound_141363440{&tClosure}));
}
