// Makes the login session's subscription object: the base registers itself with the owner, two hash tables with an
// intrusive list are put on the heap, and the callback holder starts empty.
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* p);
};
struct DefaultAllocator { const void* pVtbl; };
extern const char g_0000000141788AB8[];     // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator; // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;            // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = (IAllocator*)&g_DefaultAllocator;
    }
    return g_pAllocator;
}
inline void* operator new(unsigned long long nSize) { return GetAllocator()->Allocate(nSize, 16); }
inline void operator delete(void* p) noexcept { GetAllocator()->Free(p); }
struct Source_141125650;
struct Session_141125650
{
    const void* pVtbl;                      // 0x00
    Source_141125650* pOwner;               // 0x08
    void* pFirst;                           // 0x10
    void* pLast;                            // 0x18
    void* pEnd;                             // 0x20

    void Subscribe();   // 0x0000000141125650
};
extern const char g_00000001417BFE40[];     // 0x00000001417BFE40
extern const char g_00000001417BDE18[];     // 0x00000001417BDE18
extern const char g_00000001417BDE88[];     // 0x00000001417BDE88
struct Object_1410F9FE0;
void sub_00000001410F9FE0(Object_1410F9FE0* pThis);   // 0x00000001410F9FE0

struct Base_140C39080 : Session_141125650
{
    Base_140C39080(Source_141125650* pSource)
    {
        pVtbl = g_00000001417BFE40;
        pOwner = pSource;
        pFirst = nullptr;
        pLast = nullptr;
        pEnd = nullptr;
        Subscribe();
    }
};

struct Table_140C39080
{
    unsigned long long nBucketCount;        // 0x00
    void* pBuckets;                         // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    Table_140C39080() : nBucketCount(8), pBuckets(nullptr), nSize(0), fMaxLoadFactor(1.0f) {}
};
struct Link_140C39080
{
    void* pFirst;                           // 0x00
    Link_140C39080* pNext;                  // 0x08
    Link_140C39080* pPrev;                  // 0x10
    bool bOwned;                            // 0x18
    void* pLast;                            // 0x20

    Link_140C39080() : pFirst(nullptr), pNext(this), pPrev(this), bOwned(false), pLast(nullptr) {}
};
struct Index_140C39080
{
    Table_140C39080 tFirst;                 // 0x00
    Table_140C39080 tSecond;                // 0x20
    Link_140C39080 tOrder;                  // 0x40
};
struct Holder_140C39080
{
    const void* pVtbl;                      // 0x00
    unsigned long long nCallback;           // 0x08
    void* aStorage[4];                      // 0x10
    void* p30;                              // 0x30
    char p38[0x10];

    Holder_140C39080() : pVtbl(g_00000001417BDE88), nCallback(1), p30(nullptr)
    {
        sub_00000001410F9FE0((Object_1410F9FE0*)this);
    }
};
struct Subscription_140C39080 : Base_140C39080
{
    void* p28;                              // 0x28
    void* p30;                              // 0x30
    void* p38;                              // 0x38
    Index_140C39080* pIndex;                // 0x40
    Holder_140C39080* pHolder;              // 0x48
    bool bBusy;                             // 0x50
    int nState;                             // 0x54

    Subscription_140C39080(Source_141125650* pSource) : Base_140C39080(pSource)
    {
        pVtbl = g_00000001417BDE18;
        p28 = nullptr;
        p30 = nullptr;
        p38 = nullptr;
        pIndex = new Index_140C39080();
        pHolder = new Holder_140C39080();
        bBusy = false;
        nState = 0;
    }
};
struct Owner_140C39080
{
    Subscription_140C39080* p;
    Owner_140C39080(Subscription_140C39080* pNew) : p(pNew) {}
};

// 0x0000000140C39080
Owner_140C39080 sub_0000000140C39080(Source_141125650* pSource)
{
    return Owner_140C39080(new Subscription_140C39080(pSource));
}
