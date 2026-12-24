// iblis: std:c++17
// Creates a console variable that holds a text. While a registry exists the newest one makes it; before that the
// variable is built here and its registration is kept for later.
#include <atomic>
#include <new>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct String
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: the text is in the local buffer
    char aBuffer[16];                       // 0x18

    String(const String& t) { sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(this), t.pData, t.nSize); }
    ~String()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};
struct RefCount_14129ACC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    std::atomic<long> nUses;                // 0x08
    std::atomic<long> nWeaks;               // 0x0C

    bool Lock()
    {
        long nCount = nUses.load(std::memory_order_relaxed);
        while (nCount != 0)
        {
            if (nUses.compare_exchange_strong(nCount, nCount + 1))
                return true;
        }
        return false;
    }
    void Release()
    {
        if (nUses.fetch_sub(1) == 1)
        {
            Destroy();
            const long nLeft = nWeaks.fetch_sub(1);
            if (nLeft - 1 == 0)
                DeleteThis();
        }
    }
};
struct Payload_14129DC80;
// A shared pointer; a copy of one whose object is gone points to nothing.
struct Shared_14129DC80
{
    Payload_14129DC80* pObject;             // 0x00
    RefCount_14129ACC0* pRep;               // 0x08

    Shared_14129DC80(const Shared_14129DC80& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep && !pRep->Lock())
            pObject = nullptr;
    }
    Shared_14129DC80(Shared_14129DC80&& t) : pObject(t.pObject), pRep(t.pRep) { t.pObject = nullptr; t.pRep = nullptr; }
    ~Shared_14129DC80()
    {
        if (pRep)
            pRep->Release();
    }
    void Swap(Shared_14129DC80& t)
    {
        Payload_14129DC80* p = pObject;
        pObject = t.pObject;
        t.pObject = p;
        RefCount_14129ACC0* pR = pRep;
        pRep = t.pRep;
        t.pRep = pR;
    }
    Shared_14129DC80& operator=(const Shared_14129DC80& t) { Shared_14129DC80(t).Swap(*this); return *this; }
};
struct First_14129DC80;
struct Second_14129DC80;
struct TextView_14129DC80;
__declspec(noalias) Shared_14129DC80 sub_000000014129DC80(First_14129DC80* pFirst, Second_14129DC80* pSecond, const TextView_14129DC80& tName, const int& nValue);   // 0x000000014129DC80

struct StringView;
struct VarRef;
struct Registry
{
    void Register(const StringView& tName, const String& tDescription, String tDefault, int nFlags, VarRef& tResult);   // 0x000000014129D820
};

// A callable kept in place or on the heap; bit 0 set means a heap pointer.
struct sub_0000000140064930_Object
{
    virtual void Destroy(int nFlags);
};
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
    const void* pVtbl;

    sub_0000000140064930_Object* Get()
    {
        return bHeap ? (sub_0000000140064930_Object*)(nValue & ~1ull) : (sub_0000000140064930_Object*)this;
    }
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
extern void* g_000000014170A198[];   // 0x000000014170A198

// The variable's registration, run once a registry exists.
struct Pending_14129ACC0
{
    Tagged14005F1C0 tSlot;                  // 0x00
    Shared_14129DC80 tVar;                  // 0x08
    Shared_14129DC80* pOut;                 // 0x18

    Pending_14129ACC0(Shared_14129DC80&& t, Shared_14129DC80* p) : tVar(static_cast<Shared_14129DC80&&>(t)), pOut(p) { tSlot.pVtbl = g_000000014170A198; }
};
struct Entry_1400645C0
{
    unsigned long long aWords[5];           // 0x00

    Entry_1400645C0(const Shared_14129DC80& tVar, Shared_14129DC80& tOut) { ::new (aWords) Pending_14129ACC0(Shared_14129DC80(tVar), &tOut); }
    ~Entry_1400645C0()
    {
        if (sub_0000000140064930_Object* p = reinterpret_cast<Tagged14005F1C0*>(aWords)->Get())
        {
            p->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};
struct Vector_1400645C0
{
    Entry_1400645C0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    void PushBack(const Entry_1400645C0& tValue);   // 0x00000001400645C0
};
struct Registries_14129ACC0
{
    Vector_1400645C0 aPending;              // 0x00
    Registry*** pMap;                       // 0x18
    unsigned long long nMapSize;            // 0x20
    unsigned long long nOffset;             // 0x28
    unsigned long long nCount;              // 0x30

    bool Empty() const { return nCount == 0; }
    Registry*& Back()
    {
        const unsigned long long nLast = nCount - 1;
        return pMap[((nLast + nOffset) >> 3) & (nMapSize - 1)][(nLast + nOffset) & 7];
    }
    void Create(const StringView& tName, const String& tDescription, String tDefault, int nFlags, Shared_14129DC80& tOut);
};

// 0x000000014129ACC0
void Registries_14129ACC0::Create(const StringView& tName, const String& tDescription, String tDefault, int nFlags, Shared_14129DC80& tOut)
{
    if (!Empty())
    {
        Back()->Register(tName, tDescription, tDefault, nFlags, reinterpret_cast<VarRef&>(tOut));
        return;
    }
    const Shared_14129DC80 tNew = sub_000000014129DC80(reinterpret_cast<First_14129DC80*>(const_cast<StringView*>(&tName)), reinterpret_cast<Second_14129DC80*>(const_cast<String*>(&tDescription)), reinterpret_cast<const TextView_14129DC80&>(tDefault), nFlags);
    tOut = tNew;
    aPending.PushBack(Entry_1400645C0(tNew, tOut));
}
