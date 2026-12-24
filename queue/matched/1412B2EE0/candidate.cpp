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

struct Table_1412B2EE0
{
    unsigned long long nBuckets;            // 0x00
    void* ppBuckets;                        // 0x08
    unsigned long long nCount;              // 0x10
    float fMaxLoad;                         // 0x18

    Table_1412B2EE0() { nBuckets = 8; nCount = 0; ppBuckets = nullptr; fMaxLoad = 1.0f; }
};
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Target_1412B2EE0
{
    virtual void Destroy(int nFlags);
    virtual void Call();
};
// A callable kept inline, its vtable first, or on the heap behind a pointer whose lowest bit is set.
struct Callback_1412B2EE0
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long aWords[5];       // 0x00
    };

    Target_1412B2EE0* Get() const
    {
        return bHeap ? reinterpret_cast<Target_1412B2EE0*>(aWords[0] & ~1ull) : reinterpret_cast<Target_1412B2EE0*>(const_cast<Callback_1412B2EE0*>(this));
    }
    void Reset()
    {
        if (Target_1412B2EE0* p = Get())
        {
            p->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
    ~Callback_1412B2EE0() { Reset(); }
};
struct ImplBase_1412B2EE0
{
    virtual void DeletingDestructor();   // 0x00000001402D97C0
};
struct Console_1412B2EE0;
struct BoundA_1412B2EE0
{
    Console_1412B2EE0* pConsole;           // 0x00
};
struct BoundB_1412B2EE0
{
    void* pModules;                         // 0x00
};
struct ImplA_1412B2EE0 : ImplBase_1412B2EE0, BoundA_1412B2EE0
{
    ImplA_1412B2EE0(const BoundA_1412B2EE0& t) : BoundA_1412B2EE0(t) {}
    void DeletingDestructor() override;   // 0x000000014005F110
};
struct ImplB_1412B2EE0 : ImplBase_1412B2EE0, BoundB_1412B2EE0
{
    ImplB_1412B2EE0(const BoundB_1412B2EE0& t) : BoundB_1412B2EE0(t) {}
    void DeletingDestructor() override;   // 0x000000014005F110
};
// One of the callables above, handed over by value.
struct Function_1412B2EE0
{
    unsigned long long aWords[5];           // 0x00

    Function_1412B2EE0(const BoundA_1412B2EE0& t) { ::new ((void*)aWords) ImplA_1412B2EE0(t); }
    Function_1412B2EE0(const BoundB_1412B2EE0& t) { ::new ((void*)aWords) ImplB_1412B2EE0(t); }
    Function_1412B2EE0(const Function_1412B2EE0& t);
    ~Function_1412B2EE0();
};
struct Console_1412B2EE0
{
    virtual void Destroy();   // 0x00000001412B3380
    virtual void Add(Function_1412B2EE0 tRun, const String_1400357E0& tVerb, const String_1400357E0& tHelp, const String_1400357E0& tName);   // 0x00000001412B33D0
    virtual void Slot2();   // 0x00000001412B3B70
    virtual void Slot3();   // 0x00000001412B3BA0

    Table_1412B2EE0 tCommands;             // 0x08

    Console_1412B2EE0(void* pModules);
};

// The console's queries: adds the one that lists them and the one that flushes a module.
// 0x00000001412B2EE0
Console_1412B2EE0::Console_1412B2EE0(void* pModules)
{
    Console_1412B2EE0::Add(Function_1412B2EE0(BoundA_1412B2EE0{this}), String_1400357E0("help", 4), String_1400357E0("Display list of available queries", 33), String_1400357E0("query", 5));
    Console_1412B2EE0::Add(Function_1412B2EE0(BoundB_1412B2EE0{pModules}), String_1400357E0("flush", 5), String_1400357E0("Flush module by name, if no argument flush all of them.", 55), String_1400357E0("query.flush", 11));
}
