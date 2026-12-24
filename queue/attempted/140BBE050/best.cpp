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
extern const char g_000000014169B820[];     // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator; // 0x0000000141E3F448
extern IAllocator* g_pAllocator;            // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = (IAllocator*)&g_DefaultAllocator;
    }
    return g_pAllocator;
}
inline void* operator new(unsigned long long nSize) { return GetAllocator()->Allocate(nSize, 16); }
inline void operator delete(void* p) noexcept { GetAllocator()->Free(p); }
struct Source_1410A0F20;
struct Session_1410A0F20
{
    const void* pVtbl;                      // 0x00
    Source_1410A0F20* pOwner;               // 0x08
    void* pFirst;                           // 0x10
    void* pLast;                            // 0x18
    void* pEnd;                             // 0x20

    void Subscribe();   // 0x00000001410A0F20
};
extern const char g_00000001416D2860[];     // 0x00000001416D2860
extern const char g_00000001416D0808[];     // 0x00000001416D0808
extern const char g_00000001416D08A8[];     // 0x00000001416D08A8
struct Object_141075C40;
void sub_0000000141075C40(Object_141075C40* pThis);   // 0x0000000141075C40

struct Base_140BBE050 : Session_1410A0F20
{
    Base_140BBE050(Source_1410A0F20* pSource)
    {
        pVtbl = g_00000001416D2860;
        pOwner = pSource;
        pFirst = nullptr;
        pLast = nullptr;
        pEnd = nullptr;
        Subscribe();
    }
};

struct Table_140BBE050
{
    unsigned long long nBucketCount;        // 0x00
    void* pBuckets;                         // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    Table_140BBE050() : nBucketCount(8), pBuckets(nullptr), nSize(0), fMaxLoadFactor(1.0f) {}
};
struct Link_140BBE050
{
    void* pFirst;                           // 0x00
    Link_140BBE050* pNext;                  // 0x08
    Link_140BBE050* pPrev;                  // 0x10
    bool bOwned;                            // 0x18
    void* pLast;                            // 0x20

    Link_140BBE050() : pFirst(nullptr), pNext(this), pPrev(this), bOwned(false), pLast(nullptr) {}
};
struct Index_140BBE050
{
    Table_140BBE050 tFirst;                 // 0x00
    Table_140BBE050 tSecond;                // 0x20
    Link_140BBE050 tOrder;                  // 0x40
};
struct Holder_140BBE050
{
    const void* pVtbl;                      // 0x00
    unsigned long long nCallback;           // 0x08
    void* aStorage[4];                      // 0x10
    void* p30;                              // 0x30
    char p38[0x10];

    Holder_140BBE050() : pVtbl(g_00000001416D08A8), nCallback(1), p30(nullptr)
    {
        sub_0000000141075C40((Object_141075C40*)this);
    }
};
struct Subscription_140BBE050 : Base_140BBE050
{
    void* p28;                              // 0x28
    void* p30;                              // 0x30
    void* p38;                              // 0x38
    Index_140BBE050* pIndex;                // 0x40
    Holder_140BBE050* pHolder;              // 0x48
    bool bBusy;                             // 0x50
    int nState;                             // 0x54

    Subscription_140BBE050(Source_1410A0F20* pSource) : Base_140BBE050(pSource)
    {
        pVtbl = g_00000001416D0808;
        p28 = nullptr;
        p30 = nullptr;
        p38 = nullptr;
        pIndex = new Index_140BBE050();
        pHolder = new Holder_140BBE050();
        bBusy = false;
        nState = 0;
    }
};
struct Owner_140BBE050
{
    Subscription_140BBE050* p;
    Owner_140BBE050(Subscription_140BBE050* pNew) : p(pNew) {}
};

// 0x0000000140BBE050
Owner_140BBE050 sub_0000000140BBE050(Source_1410A0F20* pSource)
{
    return Owner_140BBE050(new Subscription_140BBE050(pSource));
}
