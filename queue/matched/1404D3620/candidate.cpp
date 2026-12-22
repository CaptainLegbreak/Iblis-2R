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

struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0
struct Manager;
struct Owner;
bool sub_0000000140C09180(Manager* pManager, Owner* pKey, String_140035890* pValue);   // 0x0000000140C09180

// A string: inline buffer, the top bit of its capacity says the storage is not owned.
struct String_1404D3620
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    String_1404D3620() : pData(aBuffer), nSize(0)
    {
        *(unsigned long long*)((char*)this + 0x10) = 0x800000000000000Full;
        aBuffer[0] = 0;
    }
    ~String_1404D3620()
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
struct Lambda_1404D3620
{
    bool bFound;                            // 0x00
    String_000000014005D060 tValue;         // 0x08

    Lambda_1404D3620(bool b, const String_1404D3620& s) : bFound(b), tValue(s.pData, s.nSize) {}
    Lambda_1404D3620(Lambda_1404D3620&& t)
        : bFound(t.bFound), tValue(static_cast<String_000000014005D060&&>(t.tValue))
    {
    }
};

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141736598[];   // 0x0000000141736598

struct CallableBase_1404D3620
{
    void** pVtbl;                           // 0x00

    CallableBase_1404D3620() : pVtbl(g_0000000141717548) {}
};

struct Callable_1404D3620 : CallableBase_1404D3620
{
    Lambda_1404D3620 tLambda;               // 0x08

    Callable_1404D3620(Lambda_1404D3620&& t) : tLambda(static_cast<Lambda_1404D3620&&>(t))
    {
        pVtbl = g_0000000141736598;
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
        void* pMemory = pfnAlloc(pAllocator, sizeof(Callable_1404D3620), 16);
        if (pMemory != this)
            aWords[0] = (U64)pMemory | 1;
        new (pMemory) Callable_1404D3620(static_cast<T&&>(t));
    }
    Callback_1404D3620(const Callback_1404D3620& t);
    ~Callback_1404D3620();
};

void sub_0000000140656250(Callback_1404D3620 tCallback);   // 0x0000000140656250

struct Object_1404D3620
{
    void sub_00000001404D3620(Owner* pKey);
};

// Looks the value up for the key and hands whether it was found, and the value, to the callback runner.
// 0x00000001404D3620
void Object_1404D3620::sub_00000001404D3620(Owner* pKey)
{
    String_1404D3620 sValue;
    Manager* pManager = (Manager*)sub_0000000140C062C0();
    bool bFound = sub_0000000140C09180(pManager, pKey, (String_140035890*)&sValue);
    sub_0000000140656250(Callback_1404D3620(Lambda_1404D3620(bFound, sValue)));
}
