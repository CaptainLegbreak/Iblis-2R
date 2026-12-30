// iblis: std:c++17
#include <atomic>
struct IAllocator_415AEB00;
struct IAllocator_415AEB00VTable
{
    void (*pReserved[4])();
    void (*pfFree)(IAllocator_415AEB00*, void*);           // +0x20
};
struct IAllocator_415AEB00
{
    const IAllocator_415AEB00VTable* pVTable;
};
IAllocator_415AEB00* FOG_GetAllocator();   // 0x0000000140B3AC60

extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)
__forceinline unsigned long long Length(const char* sz) { return *sz ? strlen(sz) : 0; }
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct String_1400357E0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;           // the top bit: the characters are in the local buffer
    char aBuffer[16];                           // 0x18

    __forceinline String_1400357E0() : nSize(0)
    {
        pData = aBuffer;
        nCapacity = 15;
        bNotOwned = 1;
        *pData = 0;
    }
     __forceinline ~String_1400357E0()
    {
        if (!bNotOwned)
        {
            void* const pAllocation = pData;
            IAllocator_415AEB00* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
    __forceinline String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    __forceinline String_1400357E0(const char* sz) { sub_000000014005CDB0(this, sz, Length(sz)); }
    __forceinline String_1400357E0(const String_1400357E0& t) { sub_000000014005CDB0(this, t.pData, t.nSize); }
    __forceinline String_1400357E0(String_1400357E0&& other)
    {
        if (!other.bNotOwned)
        {
            pData = other.pData;
            bNotOwned = 0;
            nSize = other.nSize;
            nCapacity = other.nCapacity;
            other.pData = other.aBuffer;
            other.nSize = 0;
            other.nCapacity = 15;
            other.bNotOwned = 1;
            other.pData[0] = 0;
        }
        else
            sub_000000014005CDB0(this, other.pData, other.nSize);
    }
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
};
struct String_14007A040
{
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};
__forceinline void Move(String_1400357E0& t, const String_1400357E0& tFrom) { reinterpret_cast<String_14007A040&>(t).MoveFrom(reinterpret_cast<String_14007A040&>(const_cast<String_1400357E0&>(tFrom))); }
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
struct NodeBase
{
    NodeBase* pParent;                          // 0x00
    NodeBase* pLeft;                            // 0x08
    NodeBase* pRight;                           // 0x10
    unsigned char nColor;                       // 0x18
};
// The next node in order.
__forceinline const NodeBase* Next(const NodeBase* p)
{
    if (p->pRight)
    {
        p = p->pRight;
        while (p->pLeft)
            p = p->pLeft;
    }
    else
    {
        const NodeBase* pUp = p->pParent;
        while (p == pUp->pRight)
        {
            p = pUp;
            pUp = pUp->pParent;
        }
        if (p->pRight != pUp)
            p = pUp;
    }
    return p;
}
template <class T>
struct Map
{
    struct Node : NodeBase { T t; };            // 0x20
    struct Iterator
    {
        const NodeBase* p;

        __forceinline const T& operator*() const { return static_cast<const Node*>(p)->t; }
        __forceinline Iterator& operator++() { p = Next(p); return *this; }
        __forceinline bool operator!=(const Iterator& t) const { return p != t.p; }
    };
    NodeBase tEnd;                              // 0x00  its parent is the root, its left the first
    unsigned long long nCount;                  // 0x20

    __forceinline Iterator begin() const { return Iterator{ tEnd.pLeft }; }
    __forceinline Iterator end() const { return Iterator{ &tEnd }; }
};
struct __declspec(novtable) IRefCount
{
    __forceinline explicit IRefCount(const void* pTable) : nUses(1), nWeaks(1) { *reinterpret_cast<const void**>(this) = pTable; }
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    std::atomic<int> nUses;                     // 0x08
    std::atomic<int> nWeaks;                    // 0x0c

    // Takes a use, unless the last one is gone.
    __forceinline bool Lock()
    {
        int n = nUses.load();
        while (n != 0)
            if (nUses.compare_exchange_weak(n, n + 1))
                return true;
        return false;
    }
    __forceinline void Release()
    {
        if (nUses.fetch_add(-1) == 1)
        {
            Destroy();
            if (nWeaks.fetch_add(-1) == 1)
                DeleteThis();
        }
    }
};
struct Sampler;
struct SamplerPtr
{
    Sampler* pObject;                           // 0x00
    IRefCount* pRep;                            // 0x08

    __forceinline SamplerPtr() : pObject(nullptr), pRep(nullptr) {}
    __forceinline SamplerPtr(Sampler* p, IRefCount* pCount) : pObject(p), pRep(pCount) {}
    __forceinline SamplerPtr(const SamplerPtr& t) : pObject(t.pObject)
    {
        if (t.pRep && !t.pRep->Lock())
            pObject = nullptr;
        pRep = t.pRep;
    }
    __forceinline ~SamplerPtr()
    {
        if (pRep && pRep->nUses.fetch_add(-1) == 1)
        {
            IRefCount* const p = pRep;
            p->Destroy();
            if (p->nWeaks.fetch_add(-1) == 1)
                pRep->DeleteThis();
        }
    }
    // Takes the place of what was here, as another owner of p.
    __forceinline void Take(Sampler* p, const SamplerPtr& t)
    {
        if (t.pRep && !t.pRep->Lock())
            p = nullptr;
        IRefCount* const pNew = t.pRep;
        pObject = p;
        IRefCount* const pOld = pRep;
        pRep = pNew;
        if (pOld)
            pOld->Release();
    }
};
// The body of 0x0000000141480FF0, submitted: the link step knew what it does with its arguments.
int sub_000000014144F570();   // 0x000000014144F570
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
__forceinline bool Logs() { return sub_000000014144F570() && sub_000000014144F570() <= 4; }
extern const char g_0000000141645AF8[];   // 0x0000000141645AF8
extern const char g_00000001417336D8[];   // 0x00000001417336D8
extern const char g_00000001417336F0[];   // 0x00000001417336F0
// Says for each message whether it is one of those that are sent.
struct Sampler
{
    const void* pVtbl;                          // 0x00
    float fRate;                                // 0x08

    __forceinline Sampler(const void* p, float f) : pVtbl(p), fRate(f) {}
};
// One in so many of a sender's messages.
struct EverySampler : Sampler
{
    unsigned int nCount;                        // 0x10
    float fSum;                                 // 0x14

    __forceinline explicit EverySampler(float f) : Sampler(g_00000001417336F0, f), nCount(0), fSum(1.0f) {}
};
// All or none of a sender's messages, by the sender's number.
struct SenderSampler : Sampler
{
    unsigned int nSender;                       // 0x10
    bool bIn;                                   // 0x14

    __forceinline SenderSampler(float f, unsigned int n) : Sampler(g_00000001417336D8, f), nSender(n), bIn(IsIn(f, n)) {}
    static __forceinline bool IsIn(float f, unsigned int n)
    {
        if (f == 1.0f)
            return true;
        if (f == 0.0f)
            return false;
        return n % static_cast<int>(1.0f / f) == 0;
    }
};
// The control block with the object in place.
template <class T>
struct __declspec(novtable) Control_141480FF0 : IRefCount
{
    T tObject;                                  // 0x10

    template <class... A>
    __forceinline Control_141480FF0(const A&... a) : IRefCount(g_0000000141645AF8), tObject(a...) {}
};
template <class T, class... A>
__forceinline SamplerPtr MakeShared(const A&... a)
{
    void* const p = GetAllocator()->Allocate(sizeof(Control_141480FF0<T>), 0x10);
    Control_141480FF0<T>* const pControl = p ? new (p) Control_141480FF0<T>(a...) : nullptr;
    return SamplerPtr(&pControl->tObject, pControl);
}
// Makes the sampler of a kind: 0 counts, 1 goes by the sender.
// 0x0000000141480FF0
__declspec(noinline) SamplerPtr sub_0000000141480FF0(int nKind, float fRate, unsigned int nSender)
{
    if (fRate < 0.0f || fRate > 1.0f)
    {
        if (Logs())
            sub_0000000140B57020("Telemetry", 4, "<>", 0, "FlowControl: Rate %f is out of range", fRate);
        return SamplerPtr();
    }
    switch (nKind)
    {
    case 0:
        return MakeShared<EverySampler>(fRate);
    case 1:
        return MakeShared<SenderSampler>(fRate, nSender);
    }
    if (Logs())
        sub_0000000140B57020("Telemetry", 4, "<>", 0, "FlowControl: Invalid type %d", nKind);
    return SamplerPtr();
}
// Whose messages: the service and the name.
struct Key
{
    String_1400357E0 tService;                  // 0x00
    String_1400357E0 tName;                     // 0x28
};
struct Rule
{
    float fRate;                                // 0x00
    int nKind;                                  // 0x04
};
struct Entry
{
    Key tKey;                                   // 0x00
    Rule tRule;                                 // 0x50
};
struct Tree_141472510
{
    NodeBase tEnd;                              // 0x00
    unsigned long long nCount;                  // 0x20

    Tree_141472510& operator=(const Tree_141472510& t);   // 0x0000000141472510
};
struct Samplers : Tree_141472510
{
    __forceinline Samplers()
    {
        tEnd.pParent = nullptr;
        tEnd.pLeft = &tEnd;
        tEnd.pRight = &tEnd;
        tEnd.nColor = 0;
        nCount = 0;
    }
    __forceinline Samplers(const Samplers& t) : Samplers() { Tree_141472510::operator=(t); }
    __forceinline ~Samplers() { sub_0000000141472430(); }
    SamplerPtr& operator[](const Key& tKey);   // 0x0000000141473450
    void sub_0000000141472430();   // 0x0000000141472430
};
struct Made
{
    bool bOk;                                   // 0x00
    Samplers t;                                 // 0x08

    __forceinline Made(bool b, const Samplers& a) : bOk(b), t(a) {}
};
// Makes a sampler for each rule.
// 0x0000000141481C00
Made sub_0000000141481C00(const Map<Entry>& tRules, unsigned int nSender)
{
    bool bOk = true;
    Samplers t;
    for (const Entry tEntry : tRules)
    {
        const SamplerPtr p = sub_0000000141480FF0(tEntry.tRule.nKind, tEntry.tRule.fRate, nSender);
        if (Sampler* const pObject = p.pObject)
            t[tEntry.tKey].Take(pObject, p);
        else
            bOk = false;
    }
    return Made(bOk, t);
}
