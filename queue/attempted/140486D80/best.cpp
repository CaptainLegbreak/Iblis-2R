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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct Object_140481200;
void sub_0000000140481200(Object_140481200* pThis);   // 0x0000000140481200

// The pending request kept by the registry: an optional object, its engaged flag and some state.
struct Pending_140486D80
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
            sub_0000000140481200(reinterpret_cast<Object_140481200*>(aValue));
        bEngaged = false;
        b129 = false;
        b12A = false;
        n12C = 0;
        b130 = false;
        b128 = false;
    }
};

struct Registry_140B8B7B0
{
    char _unk0x00[0x5162F0];
    Pending_140486D80 tPending;             // 0x5162F0
};
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
struct Manager;
struct Owner;
bool sub_0000000140B8E4B0(Manager* pManager, Owner* pKey, String_1400357E0* pValue);   // 0x0000000140B8E4B0

// A string: inline buffer, the top bit of its capacity says the storage is not owned.
struct String_140486D80
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    String_140486D80() : pData(aBuffer), nSize(0)
    {
        *(unsigned long long*)((char*)this + 0x10) = 0x800000000000000Full;
        aBuffer[0] = 0;
    }
    ~String_140486D80()
    {
        if (!bNotOwned)
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

// The same string as a capture, built from another's text.
struct String_000000014005D040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10: negative while the storage is not owned
    char aBuffer[0x10];                     // 0x18

    String_000000014005D040(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDB0((String_1400357E0*)this, pText, nLength);
    }
    String_000000014005D040(String_000000014005D040&& other);   // 0x000000014005D040
    ~String_000000014005D040()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

// What the callback runs: whether the value was found, and the value.
struct Lambda_140486D80
{
    bool bFound;                            // 0x00
    String_000000014005D040 tValue;         // 0x08

    Lambda_140486D80(bool b, const String_140486D80& s) : bFound(b), tValue(s.pData, s.nSize) {}
    Lambda_140486D80(Lambda_140486D80&& t)
        : bFound(t.bFound), tValue(static_cast<String_000000014005D040&&>(t.tValue))
    {
    }
};

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141649900[];   // 0x0000000141649900

struct CallableBase_140486D80
{
    void** pVtbl;                           // 0x00

    CallableBase_140486D80() : pVtbl(g_000000014162B7F8) {}
};

struct Callable_140486D80 : CallableBase_140486D80
{
    Lambda_140486D80 tLambda;               // 0x08

    Callable_140486D80(Lambda_140486D80&& t) : tLambda(static_cast<Lambda_140486D80&&>(t))
    {
        pVtbl = g_0000000141649900;
    }
};

// A callable: inline storage, or a tagged heap pointer in its first word.
struct Callback_140486F20
{
    U64 aWords[5];

    template <class T> Callback_140486F20(T t)
    {
        aWords[0] = 1;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
        void* pMemory = pfnAlloc(pAllocator, sizeof(Callable_140486D80), 16);
        if (pMemory != this)
            aWords[0] = (U64)pMemory | 1;
        new (pMemory) Callable_140486D80(static_cast<T&&>(t));
    }
    Callback_140486F20(const Callback_140486F20& t);
    ~Callback_140486F20();
};

void sub_00000001405E6920(Callback_140486F20 tCallback);   // 0x00000001405E6920

struct Object_140486D80
{
    void sub_0000000140486D80(Owner* pKey);
};

// Looks the value up for the key (clearing the pending request when it is missing) and hands whether it was found, and the value, to the callback runner.
// 0x0000000140486D80
void Object_140486D80::sub_0000000140486D80(Owner* pKey)
{
    String_140486D80 sValue;
    Manager* pManager = (Manager*)sub_0000000140B8B7B0();
    bool bFound = sub_0000000140B8E4B0(pManager, pKey, (String_1400357E0*)&sValue);
    if (!bFound)
        sub_0000000140B8B7B0()->tPending.Reset();
    sub_00000001405E6920(Callback_140486F20(Lambda_140486D80(bFound, sValue)));
}
