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

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct Target_14137BAD0
{
    virtual void Destroy(int nFlags);
};
// A callable kept inline, its vtable first, or on the heap behind a pointer whose lowest bit is set.
struct Callback_14137BAD0
{
    unsigned long long aWords[5];           // 0x00

    ~Callback_14137BAD0()
    {
        Target_14137BAD0* pTarget = (*reinterpret_cast<const unsigned char*>(aWords) & 1)
            ? reinterpret_cast<Target_14137BAD0*>(aWords[0] & ~1ull)
            : reinterpret_cast<Target_14137BAD0*>(this);
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

extern const char g_00000001415F6C40[];   // 0x00000001415F6C40
struct Handle_1401ADFB0
{
    void* pObject;                          // 0x00
    void* pRep;                             // 0x08

    Handle_1401ADFB0& operator=(const Handle_1401ADFB0& tOther);   // 0x00000001401ADFB0
};
struct Address_141346120
{
    int nKind;                              // 0x00
    String_140035890 tText;                 // 0x08
    int n30;                                // 0x30
    unsigned short nPort;                   // 0x34
};
struct Relay_14137BAD0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual Address_141346120 GetAddress();
};
struct Timers_14137BAD0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual unsigned long long Start(const String_140035890& tName, unsigned int nMilliseconds, const Callback_14137BAD0& tCallback);
    virtual void Stop(unsigned long long nTimer);
};
struct Listener_14137BAD0
{
    virtual void Slot0();
    virtual void Ready(unsigned short nPort);
};
struct Table_1382790;
void sub_0000000141382790(Table_1382790* p);   // 0x0000000141382790
struct Service_14137BAD0
{
    char unk0x00[0x28];
    Timers_14137BAD0* pTimers;             // 0x28
    char unk0x30[0x210 - 0x30];
    Listener_14137BAD0 tListener;          // 0x210
    char unk0x218[0x240 - 0x218];
    bool b240;                              // 0x240
    bool b241;                              // 0x241
    Handle_1401ADFB0 tRelay;                // 0x248
    char unk0x258[0x308 - 0x258];
    unsigned long long nTimer;              // 0x308
    char unk0x310[0x368 - 0x310];
    void* p368;                             // 0x368
    char unk0x370[8];
    char aTable[0x20];                      // 0x378

    unsigned short GetPort()
    {
        if (!tRelay.pObject || b241 || b240)
            return 0;
        return reinterpret_cast<Relay_14137BAD0*>(tRelay.pObject)->GetAddress().nPort;
    }
    void Restart();
};
void sub_0000000141381A80(void* pThis);   // 0x0000000141381A80
struct Bound_14137BAD0
{
    Service_14137BAD0* pService;           // 0x00
};
void sub_0000000141381EF0(Bound_14137BAD0* pBound);   // 0x0000000141381EF0
// iblis: differs only the first argument is set at this call
struct ImplBase_14137BAD0
{
    virtual void DeletingDestructor();   // 0x0000000140322CB0
};
// The callable: its captures behind its vtable.
struct Impl_14137BAD0 : ImplBase_14137BAD0, Bound_14137BAD0
{
    Impl_14137BAD0(const Bound_14137BAD0& t) : Bound_14137BAD0(t) {}
    void DeletingDestructor() override;   // 0x000000014005F330
};
struct Callback2_14137BAD0 : Callback_14137BAD0
{
    Callback2_14137BAD0(const Bound_14137BAD0& t) { new (aWords) Impl_14137BAD0(t); }
};
inline void Service_14137BAD0::Restart()
{
    Bound_14137BAD0 tSelf = {this};
    sub_0000000141382790(reinterpret_cast<Table_1382790*>(aTable));
    pTimers->Stop(nTimer);
    nTimer = 0;
    nTimer = pTimers->Start(String_140035890(g_00000001415F6C40, 0), 30000, Callback2_14137BAD0(Bound_14137BAD0{this}));
    if (!p368)
        sub_0000000141381A80(this);
    else
        sub_0000000141381EF0(&tSelf);
}
struct Closure_14137BAD0
{
    Service_14137BAD0* pService;           // 0x00
    Handle_1401ADFB0 tRelay;                // 0x08

    void sub_000000014137BAD0();
};

// Takes the relay that was made: starts again with it and says which port it has.
// 0x000000014137BAD0
void Closure_14137BAD0::sub_000000014137BAD0()
{
    pService->tRelay = tRelay;
    pService->b240 = false;
    pService->Restart();
    pService->tListener.Ready(pService->GetPort());
}
