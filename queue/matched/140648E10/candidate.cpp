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

struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
struct Manager;
struct Owner;
bool sub_0000000140B8E4B0(Manager* pManager, Owner* pKey, String_1400357E0* pValue);   // 0x0000000140B8E4B0

// A string: inline buffer, the top bit of its capacity says the storage is not owned.
struct String_140648E10
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    String_140648E10() : pData(aBuffer), nSize(0)
    {
        *(unsigned long long*)((char*)this + 0x10) = 0x800000000000000Full;
        aBuffer[0] = 0;
    }
    String_140648E10(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDB0((String_1400357E0*)this, pText, nLength);
    }
    ~String_140648E10()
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

struct Object_140648E10;

// What the callback runs: the object, whether the value was found, and the value.
struct Lambda_140648E10
{
    Object_140648E10* pObject;              // 0x00
    bool bFound;                            // 0x08
    String_000000014005D040 tValue;         // 0x10

    Lambda_140648E10(Object_140648E10* p, bool b, const String_140648E10& s) : pObject(p), bFound(b), tValue(s.pData, s.nSize) {}
    Lambda_140648E10(Lambda_140648E10&& t)
        : pObject(t.pObject), bFound(t.bFound), tValue(static_cast<String_000000014005D040&&>(t.tValue))
    {
    }
};

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141658580[];   // 0x0000000141658580

struct CallableBase_140648E10
{
    void** pVtbl;                           // 0x00

    CallableBase_140648E10() : pVtbl(g_000000014162B7F8) {}
};

struct Callable_140648E10 : CallableBase_140648E10
{
    Lambda_140648E10 tLambda;               // 0x08

    Callable_140648E10(Lambda_140648E10&& t) : tLambda(static_cast<Lambda_140648E10&&>(t))
    {
        pVtbl = g_0000000141658580;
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
        void* pMemory = pfnAlloc(pAllocator, sizeof(Callable_140648E10), 16);
        if (pMemory != this)
            aWords[0] = (U64)pMemory | 1;
        new (pMemory) Callable_140648E10(static_cast<T&&>(t));
    }
    Callback_140486F20(const Callback_140486F20& t);
    ~Callback_140486F20();
};

void sub_00000001405E6920(Callback_140486F20 tCallback);   // 0x00000001405E6920

struct Object_140648E10
{
    void sub_0000000140648E10(Owner* pKey);
};

// Looks the value up for the key and hands the result to the callback runner.
// 0x0000000140648E10
void Object_140648E10::sub_0000000140648E10(Owner* pKey)
{
    String_140648E10 sValue("", 0);
    Manager* pManager = (Manager*)sub_0000000140B8B7B0();
    bool bFound = sub_0000000140B8E4B0(pManager, pKey, (String_1400357E0*)&sValue);
    sub_00000001405E6920(Callback_140486F20(Lambda_140648E10(this, bFound, sValue)));
}
