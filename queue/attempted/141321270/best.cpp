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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct String
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: the text is in the local buffer
    char aBuffer[16];                       // 0x18

    String(const String& t) { sub_000000014005CDA0(reinterpret_cast<String_140035890*>(this), t.pData, t.nSize); }
    ~String()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};
struct RefCount_141321270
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
struct Payload_141324230;
// A shared pointer; a copy of one whose object is gone points to nothing.
struct Shared_141324230
{
    Payload_141324230* pObject;             // 0x00
    RefCount_141321270* pRep;               // 0x08

    Shared_141324230(const Shared_141324230& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep && !pRep->Lock())
            pObject = nullptr;
    }
    Shared_141324230(Shared_141324230&& t) : pObject(t.pObject), pRep(t.pRep) { t.pObject = nullptr; t.pRep = nullptr; }
    ~Shared_141324230()
    {
        if (pRep)
            pRep->Release();
    }
    void Swap(Shared_141324230& t)
    {
        Payload_141324230* p = pObject;
        pObject = t.pObject;
        t.pObject = p;
        RefCount_141321270* pR = pRep;
        pRep = t.pRep;
        t.pRep = pR;
    }
    Shared_141324230& operator=(const Shared_141324230& t) { Shared_141324230(t).Swap(*this); return *this; }
};
struct First_141324230;
struct Second_141324230;
struct TextView_141324230;
__declspec(noalias) Shared_141324230 sub_0000000141324230(First_141324230* pFirst, Second_141324230* pSecond, const TextView_141324230& tName, const int& nValue);   // 0x0000000141324230

struct StringView;
struct VarRef;
struct Registry
{
    void Register(const StringView& tName, const String& tDescription, String tDefault, int nFlags, VarRef& tResult);   // 0x0000000141323DD0
};

// A callable kept in place or on the heap; bit 0 set means a heap pointer.
struct sub_0000000140069E80_Object
{
    virtual void Destroy(int nFlags);
};
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
    const void* pVtbl;

    sub_0000000140069E80_Object* Get()
    {
        return bHeap ? (sub_0000000140069E80_Object*)(nValue & ~1ull) : (sub_0000000140069E80_Object*)this;
    }
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
extern void* g_00000001417F7338[];   // 0x00000001417F7338

// The variable's registration, run once a registry exists.
struct Pending_141321270
{
    Tagged14005F1C0 tSlot;                  // 0x00
    Shared_141324230 tVar;                  // 0x08
    Shared_141324230* pOut;                 // 0x18

    Pending_141321270(Shared_141324230&& t, Shared_141324230* p) : tVar(static_cast<Shared_141324230&&>(t)), pOut(p) { tSlot.pVtbl = g_00000001417F7338; }
};
struct Entry_140069B10
{
    unsigned long long aWords[5];           // 0x00

    Entry_140069B10(const Shared_141324230& tVar, Shared_141324230& tOut) { ::new (aWords) Pending_141321270(Shared_141324230(tVar), &tOut); }
    ~Entry_140069B10()
    {
        if (sub_0000000140069E80_Object* p = reinterpret_cast<Tagged14005F1C0*>(aWords)->Get())
        {
            p->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};
struct Vector_140069B10
{
    Entry_140069B10* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    void PushBack(const Entry_140069B10& tValue);   // 0x0000000140069B10
};
struct Registries_141321270
{
    Vector_140069B10 aPending;              // 0x00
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
    void Create(const StringView& tName, const String& tDescription, String tDefault, int nFlags, Shared_141324230& tOut);
};

// 0x0000000141321270
void Registries_141321270::Create(const StringView& tName, const String& tDescription, String tDefault, int nFlags, Shared_141324230& tOut)
{
    if (!Empty())
    {
        Back()->Register(tName, tDescription, tDefault, nFlags, reinterpret_cast<VarRef&>(tOut));
        return;
    }
    const Shared_141324230 tNew = sub_0000000141324230(reinterpret_cast<First_141324230*>(const_cast<StringView*>(&tName)), reinterpret_cast<Second_141324230*>(const_cast<String*>(&tDescription)), reinterpret_cast<const TextView_141324230&>(tDefault), nFlags);
    tOut = tNew;
    aPending.PushBack(Entry_140069B10(tNew, tOut));
}
