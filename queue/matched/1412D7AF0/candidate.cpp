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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
void sub_00000001412D6CD0(String_1400357E0* pOut, void* pAddress);   // 0x00000001412D6CD0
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
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    explicit String_1400357E0(void* pAddress) { sub_00000001412D6CD0(this, pAddress); }
    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0
unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Target_1412D7AF0
{
    virtual void Destroy(int nFlags);
    virtual void Call();
};
// A callable kept inline, its vtable first, or on the heap behind a pointer whose lowest bit is set.
struct Callback_1412D7AF0
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long aWords[5];       // 0x00
    };

    Target_1412D7AF0* Get() const
    {
        return bHeap ? reinterpret_cast<Target_1412D7AF0*>(aWords[0] & ~1ull) : reinterpret_cast<Target_1412D7AF0*>(const_cast<Callback_1412D7AF0*>(this));
    }
    void Reset()
    {
        if (Target_1412D7AF0* p = Get())
        {
            p->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
    bool IsEmpty() const { return (*reinterpret_cast<const unsigned char*>(aWords) & 1) && !(aWords[0] & ~1ull); }
    Callback_1412D7AF0() {}
    Callback_1412D7AF0(const Callback_1412D7AF0& t)
    {
        aWords[0] = 1;
        sub_000000014006E5A0(reinterpret_cast<Storage_14006E5A0*>(this), reinterpret_cast<Storage_14006E5A0*>(const_cast<Callback_1412D7AF0*>(&t)));
    }
    Callback_1412D7AF0(Callback_1412D7AF0&& t)
    {
        sub_000000014007FF80(aWords, t.aWords);
    }
    ~Callback_1412D7AF0() { Reset(); }
    Callback_1412D7AF0& operator=(const Callback_1412D7AF0& t)
    {
        if (&t != this)
        {
            Reset();
            sub_000000014006E5A0(reinterpret_cast<Storage_14006E5A0*>(this), reinterpret_cast<Storage_14006E5A0*>(const_cast<Callback_1412D7AF0*>(&t)));
        }
        return *this;
    }
};
struct ImplBase_1412D7AF0
{
    virtual void DeletingDestructor();   // 0x00000001402D97C0
};
struct Closure_1412D7AF0;
struct Bound_1412D7AF0
{
    Closure_1412D7AF0* pClosure;           // 0x00
};
struct Impl_1412D7AF0 : ImplBase_1412D7AF0, Bound_1412D7AF0
{
    Impl_1412D7AF0(const Bound_1412D7AF0& t) : Bound_1412D7AF0(t) {}
    void DeletingDestructor() override;   // 0x000000014005F110
};
struct Callback2_1412D7AF0 : Callback_1412D7AF0
{
    Callback2_1412D7AF0(const Bound_1412D7AF0& t) { ::new ((void*)aWords) Impl_1412D7AF0(t); }
};
struct String_14007A040
{
    void* p00;                              // 0x00
    char a[0x20];                           // 0x08

    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
    String_14007A040& operator=(String_14007A040&& t) { MoveFrom(t); return *this; }
};
struct Object_1412D6300;
void sub_00000001412D6300(Object_1412D6300* pMember);   // 0x00000001412D6300
struct ISource_1412D5C50;
struct Source_1412D7AF0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void* GetAddress();
};
struct Snapshot_1412D5C50
{
    const void* pVtbl;                      // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    int n28;                                // 0x28
    String_14007A040 s30;                   // 0x30
    String_14007A040 s58;                   // 0x58
    String_14007A040 s80;                   // 0x80
    String_14007A040 sA8;                   // 0xA8
    String_14007A040 sD0;                   // 0xD0
    String_14007A040 sF8;                   // 0xF8

    Snapshot_1412D5C50(ISource_1412D5C50* pSource);   // 0x00000001412D5C50
    ~Snapshot_1412D5C50() { sub_00000001412D6300(reinterpret_cast<Object_1412D6300*>(this)); }
    Snapshot_1412D5C50& operator=(Snapshot_1412D5C50&& t)
    {
        p08 = t.p08;
        p10 = t.p10;
        p18 = t.p18;
        p20 = t.p20;
        n28 = t.n28;
        s30 = static_cast<String_14007A040&&>(t.s30);
        s58 = static_cast<String_14007A040&&>(t.s58);
        s80 = static_cast<String_14007A040&&>(t.s80);
        sA8 = static_cast<String_14007A040&&>(t.sA8);
        sD0 = static_cast<String_14007A040&&>(t.sD0);
        sF8 = static_cast<String_14007A040&&>(t.sF8);
        return *this;
    }
};
void sub_00000001412CF7A0(void* a0);   // 0x00000001412CF7A0
struct Timers_1412D7AF0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Cancel(unsigned long long nTimer);
};
struct Client_1412D7AF0
{
    char unk0x000[0x130];
    String_1400357E0 tAddress;              // 0x130
    char unk0x158[0x198 - 0x158];
    Timers_1412D7AF0* pTimers;             // 0x198
    char unk0x1A0[0x2A0 - 0x1A0];
    Callback_1412D7AF0 tOnState;           // 0x2A0
    char unk0x2C8[0x10];
    unsigned long long nTimer;              // 0x2D8
    int nState;                             // 0x2E0

    void Connect(const String_1400357E0& t, const Callback_1412D7AF0& tCallback)
    {
        nState = 2;
        tAddress.assign(t.pData, t.nSize);
        tOnState = tCallback;
        if (nTimer)
        {
            pTimers->Cancel(nTimer);
            nTimer = 0;
        }
        sub_00000001412CF7A0(this);
    }
};
struct Closure_1412D7AF0
{
    char unk0x00[0x28];
    Client_1412D7AF0* pClient;             // 0x28
    char unk0x30[0x70];
    Snapshot_1412D5C50 tSnapshot;           // 0x98
};

// Keeps what the source says, and connects the client to the address in it.
// 0x00000001412D7AF0
void sub_00000001412D7AF0(Closure_1412D7AF0* pClosure, ISource_1412D5C50* pSource)
{
    Closure_1412D7AF0& tClosure = *pClosure;
    tClosure.tSnapshot = Snapshot_1412D5C50(pSource);
    String_1400357E0 tAddress(reinterpret_cast<Source_1412D7AF0&>(tClosure.tSnapshot).GetAddress());
    tClosure.pClient->Connect(tAddress, Callback2_1412D7AF0(Bound_1412D7AF0{&tClosure}));
}
