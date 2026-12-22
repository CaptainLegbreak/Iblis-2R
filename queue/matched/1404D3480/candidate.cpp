#include <new>

using U64 = unsigned long long;

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct Object_14008B440;
void sub_000000014008B440(Object_14008B440* pThis);   // 0x000000014008B440

// The pending request kept by the registry: an optional object, its engaged flag and some state.
struct Pending_1404D3480
{
    char aValue[0x120];                     // 0x000
    bool bEngaged;                          // 0x120
    char _unk0x121[7];
    bool b128;                              // 0x128
    bool b129;                              // 0x129
    bool b12A;                              // 0x12A
    int n12C;                               // 0x12C
    bool b130;                              // 0x130

    __forceinline void Reset()
    {
        if (bEngaged)
            sub_000000014008B440(reinterpret_cast<Object_14008B440*>(aValue));
        bEngaged = false;
        b129 = false;
        b12A = false;
        n12C = 0;
        b130 = false;
        b128 = false;
    }
};

struct Registry_140C062C0
{
    char _unk0x00[0x5162F0];
    Pending_1404D3480 tPending;             // 0x5162F0
};
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0
struct Manager;
struct Owner;
bool sub_0000000140C09180(Manager* pManager, Owner* pKey, String_140035890* pValue);   // 0x0000000140C09180

// A string: inline buffer, the top bit of its capacity says the storage is not owned.
struct String_1404D3480
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    String_1404D3480() : pData(aBuffer), nSize(0)
    {
        *(unsigned long long*)((char*)this + 0x10) = 0x800000000000000Full;
        aBuffer[0] = 0;
    }
    ~String_1404D3480()
    {
        if (!bNotOwned)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

// The same string as a capture, built from another's text.
struct String_000000014005D060
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10: negative while the storage is not owned
    char aBuffer[0x10];                     // 0x18

    String_000000014005D060(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDA0((String_140035890*)this, pText, nLength);
    }
    String_000000014005D060(String_000000014005D060&& other);   // 0x000000014005D060
    ~String_000000014005D060()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

// What the callback runs: whether the value was found, and the value.
struct Lambda_1404D3480
{
    bool bFound;                            // 0x00
    String_000000014005D060 tValue;         // 0x08

    Lambda_1404D3480(bool b, const String_1404D3480& s) : bFound(b), tValue(s.pData, s.nSize) {}
    Lambda_1404D3480(Lambda_1404D3480&& t)
        : bFound(t.bFound), tValue(static_cast<String_000000014005D060&&>(t.tValue))
    {
    }
};

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141736370[];   // 0x0000000141736370

struct CallableBase_1404D3480
{
    void** pVtbl;                           // 0x00

    CallableBase_1404D3480() : pVtbl(g_0000000141717548) {}
};

struct Callable_1404D3480 : CallableBase_1404D3480
{
    Lambda_1404D3480 tLambda;               // 0x08

    Callable_1404D3480(Lambda_1404D3480&& t) : tLambda(static_cast<Lambda_1404D3480&&>(t))
    {
        pVtbl = g_0000000141736370;
    }
};

// A callable: inline storage, or a tagged heap pointer in its first word.
struct Callback_1404D3620
{
    U64 aWords[5];

    template <class T> Callback_1404D3620(T t)
    {
        aWords[0] = 1;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
        void* pMemory = pfnAlloc(pAllocator, sizeof(Callable_1404D3480), 16);
        if (pMemory != this)
            aWords[0] = (U64)pMemory | 1;
        new (pMemory) Callable_1404D3480(static_cast<T&&>(t));
    }
    Callback_1404D3620(const Callback_1404D3620& t);
    ~Callback_1404D3620();
};

void sub_0000000140656250(Callback_1404D3620 tCallback);   // 0x0000000140656250

struct Object_1404D3480
{
    void sub_00000001404D3480(Owner* pKey);
};

// Looks the value up for the key (clearing the pending request when it is missing) and hands whether it was found, and the value, to the callback runner.
// 0x00000001404D3480
void Object_1404D3480::sub_00000001404D3480(Owner* pKey)
{
    String_1404D3480 sValue;
    Manager* pManager = (Manager*)sub_0000000140C062C0();
    bool bFound = sub_0000000140C09180(pManager, pKey, (String_140035890*)&sValue);
    if (!bFound)
        sub_0000000140C062C0()->tPending.Reset();
    sub_0000000140656250(Callback_1404D3620(Lambda_1404D3480(bFound, sValue)));
}
