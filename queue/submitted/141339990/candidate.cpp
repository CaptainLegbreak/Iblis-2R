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

struct Table_141339990
{
    unsigned long long nBuckets;            // 0x00
    void* ppBuckets;                        // 0x08
    unsigned long long nCount;              // 0x10
    float fMaxLoad;                         // 0x18

    Table_141339990() { nBuckets = 8; nCount = 0; ppBuckets = nullptr; fMaxLoad = 1.0f; }
};
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Target_141339990
{
    virtual void Destroy(int nFlags);
    virtual void Call();
};
// A callable kept inline, its vtable first, or on the heap behind a pointer whose lowest bit is set.
struct Callback_141339990
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long aWords[5];       // 0x00
    };

    Target_141339990* Get() const
    {
        return bHeap ? reinterpret_cast<Target_141339990*>(aWords[0] & ~1ull) : reinterpret_cast<Target_141339990*>(const_cast<Callback_141339990*>(this));
    }
    void Reset()
    {
        if (Target_141339990* p = Get())
        {
            p->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
    ~Callback_141339990() { Reset(); }
};
struct ImplBase_141339990
{
    virtual void DeletingDestructor();   // 0x0000000140322CB0
};
struct Console_141339990;
struct BoundA_141339990
{
    Console_141339990* pConsole;           // 0x00
};
struct BoundB_141339990
{
    void* pModules;                         // 0x00
};
struct ImplA_141339990 : ImplBase_141339990, BoundA_141339990
{
    ImplA_141339990(const BoundA_141339990& t) : BoundA_141339990(t) {}
    void DeletingDestructor() override;   // 0x000000014005F330
};
struct ImplB_141339990 : ImplBase_141339990, BoundB_141339990
{
    ImplB_141339990(const BoundB_141339990& t) : BoundB_141339990(t) {}
    void DeletingDestructor() override;   // 0x000000014005F330
};
// One of the callables above, handed over by value.
struct Function_141339990
{
    unsigned long long aWords[5];           // 0x00

    Function_141339990(const BoundA_141339990& t) { ::new ((void*)aWords) ImplA_141339990(t); }
    Function_141339990(const BoundB_141339990& t) { ::new ((void*)aWords) ImplB_141339990(t); }
    Function_141339990(const Function_141339990& t);
    ~Function_141339990();
};
struct Console_141339990
{
    virtual void Destroy();   // 0x0000000141339E30
    virtual void Add(Function_141339990 tRun, const String_140035890& tVerb, const String_140035890& tHelp, const String_140035890& tName);   // 0x0000000141339E80
    virtual void Slot2();   // 0x000000014133A620
    virtual void Slot3();   // 0x000000014133A650

    Table_141339990 tCommands;             // 0x08

    Console_141339990(void* pModules);
};

// The console's queries: adds the one that lists them and the one that flushes a module.
// 0x0000000141339990
Console_141339990::Console_141339990(void* pModules)
{
    Console_141339990::Add(Function_141339990(BoundA_141339990{this}), String_140035890("help", 4), String_140035890("Display list of available queries", 33), String_140035890("query", 5));
    Console_141339990::Add(Function_141339990(BoundB_141339990{pModules}), String_140035890("flush", 5), String_140035890("Flush module by name, if no argument flush all of them.", 55), String_140035890("query.flush", 11));
}
