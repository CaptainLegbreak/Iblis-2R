#include <new>
// 0x140E8AF90's body, in the unit because link-time code generation knew what it does with its arguments and registers
namespace callee_140E8AF90 {
extern int g_0000000141C48F60;   // 0x0000000141C48F60

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10


typedef void* (*Realloc_0000000140FBD9C0)(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern Realloc_0000000140FBD9C0 g_0000000141CF8050;   // 0x0000000141CF8050
void* sub_0000000140771CE0(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771CE0

inline void* Reallocate(void* pMemory, unsigned long long nSize)
{
    if (!nSize)
    {
        if (pMemory)
        {
            if (g_0000000141CF8068)
                g_0000000141CF8068(pMemory, (int)nSize);
            else
                sub_0000000140771F10(pMemory, (int)nSize);
        }
        return nullptr;
    }
    if (g_0000000141CF8050)
        return g_0000000141CF8050(pMemory, nSize, 8, 0);
    return sub_0000000140771CE0(pMemory, nSize, 8, 0);
}

// A bound call: an object and the function to call with it.
struct Delegate_140E8AF90
{
    void* pObject;                          // 0x00
    void (*pfnCall)(void*);                 // 0x08

    Delegate_140E8AF90() : pObject(nullptr), pfnCall(nullptr) {}
    Delegate_140E8AF90(const Delegate_140E8AF90& t) : pObject(nullptr), pfnCall(nullptr) { pfnCall = t.pfnCall; pObject = t.pObject; }
    bool IsSet() const { return pObject || pfnCall; }
};

struct Index_140E8AF90
{
    int nIndex;

    Index_140E8AF90(int n) : nIndex(n) {}
    Index_140E8AF90(const Index_140E8AF90& t) : nIndex(t.nIndex) {}
};

// A growable array: grown by half plus 8 when full.
struct Array_140E8AF90
{
    typedef Delegate_140E8AF90 Element;

    Element* pData;                         // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    __forceinline bool SetCapacity(unsigned int nCount)
    {
        void* pNew = Reallocate(pData, (unsigned long long)nCount * sizeof(Element));
        if (!pNew)
            return false;
        pData = (Element*)pNew;
        nCapacity = nCount;
        return true;
    }

    __forceinline Index_140E8AF90 Add(const Element& tValue)
    {
        unsigned int nIndex = nSize;
        if (nIndex >= nCapacity)
        {
            unsigned int nNewSize = nIndex + 1;
            unsigned int nGrow;
            if (!nNewSize)
                nGrow = nNewSize + 8;
            else
            {
                nGrow = nNewSize + 8 + (nNewSize >> 1);
                if (nGrow < nNewSize)
                    return g_0000000141C48F60;
            }
            if (!SetCapacity(nGrow))
                return g_0000000141C48F60;
        }
        nSize = nIndex + 1;
        void* pSlot = &pData[nIndex];
        if (pSlot)
            new (pSlot) Element(tValue);
        return nIndex;
    }
};

// Appends a bound call to the list and returns its index, or the index that means none when memory runs out.
// 0x0000000140E8AF90
static __declspec(noinline) Index_140E8AF90* sub_0000000140E8AF90(Array_140E8AF90* pArray, Index_140E8AF90* pIndex, const Delegate_140E8AF90* pDelegate)
{
    return new (pIndex) Index_140E8AF90(pArray->Add(*pDelegate));
}
}
extern "C" void _mm_mfence(void);
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchange)

struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;
};

struct Delegate_140F319A0
{
    void* pObject;                          // 0x00
    void (*pfnCall)(void*);                 // 0x08
};
struct SharedLock_1408CD130;
struct Guard_1408CD130
{
    long volatile* pLock;
};

struct Delegate_140F319A0;
// A list of handlers behind a lock.
struct Event_140FE0DB0
{
    char aHandlers[0x10];                   // 0x00
    long volatile nLock;                    // 0x10

    __forceinline void Add(const Delegate_140F319A0& tDelegate, int& nIndex);
};

struct Source_140FE0DB0 : Shared_00000001405A5060
{
    char unk0x10[0x4C - 0x10];
    unsigned bFlag0 : 1;                    // 0x4C
    unsigned bFlag1 : 1;
    unsigned bFlag2 : 1;
    unsigned bFlag3 : 1;
    unsigned bFlag4 : 1;
    unsigned bFlag5 : 1;
    char unk0x50[0x1C8 - 0x50];
    Event_140FE0DB0 tListeners;             // 0x1C8
};

struct ViewFlags_140FE0DB0
{
    unsigned bA : 1;
    unsigned bB : 1;
    unsigned bC : 1;
    unsigned bD : 1;
    unsigned bE : 1;
    unsigned bF : 1;
    unsigned nPad : 10;
    unsigned bA2 : 1;
    unsigned bB2 : 1;
    unsigned bC2 : 1;
    unsigned bD2 : 1;
    unsigned bE2 : 1;
    unsigned bF2 : 1;
};

struct View_140FE0DB0
{
    char unk0x00[0x14];
    unsigned nFlags;                        // 0x14
    char unk0x18[0x70 - 0x18];
    SharedRef_00000001405A5060 tSource;     // 0x70
    char unk0x78[8];
    void* p80;                              // 0x80
};

void* sub_00000001402DCFB0(void* pValue);   // 0x00000001402DCFB0
void sub_00000001408D2A70(void* pListeners, Delegate_140F319A0* pDelegate);   // 0x00000001408D2A70
void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780
Guard_1408CD130* sub_00000001408CD130(Guard_1408CD130* pGuard, SharedLock_1408CD130* pLock);   // 0x00000001408CD130
__forceinline void call_140E8AF90(void* a0, int* a1, Delegate_140F319A0* a2) { callee_140E8AF90::sub_0000000140E8AF90((callee_140E8AF90::Array_140E8AF90*)a0, (callee_140E8AF90::Index_140E8AF90*)a1, (const callee_140E8AF90::Delegate_140E8AF90*)a2); }
void sub_0000000140FE08E0(void* pThis);   // 0x0000000140FE08E0
// iblis: differs also stored as the plain callback of the list it is hooked into

struct Slot_140FE0DB0
{
    int nIndex;
    int nPad;
};

inline unsigned MakeFlags(bool a, bool b, bool c, bool d, bool e, bool f)
{
    return (((((f << 1 | e) << 1 | d) << 1 | c) << 1 | b) << 1) | a;
}

__forceinline void Event_140FE0DB0::Add(const Delegate_140F319A0& tDelegate, int& nIndex)
{
    Guard_1408CD130 tGuard;
    sub_00000001408CD130(&tGuard, (SharedLock_1408CD130*)&nLock);
    call_140E8AF90(aHandlers, &nIndex, const_cast<Delegate_140F319A0*>(&tDelegate));
    _mm_mfence();
    _InterlockedExchange(tGuard.pLock, 0);
}

// Points the view at a new source: unhooks its change callback from the old source, takes the new one, copies the
// new source's flags into its own and hooks the callback into the new source under its listener lock, then refreshes.
// 0x0000000140FE0DB0
void sub_0000000140FE0DB0(View_140FE0DB0* pThis, Shared_00000001405A5060** ppSource, Slot_140FE0DB0 tSlot)
{
    // non-original: a struct of one member; it decides which register the value is kept in.
    struct Kept_pSource
    {
        Source_140FE0DB0* v;
    };
    Kept_pSource tPSource;
    tPSource.v = (Source_140FE0DB0*)pThis->tSource.pShared;
    pThis->p80 = nullptr;
    if (tPSource.v != *ppSource)
    {
        if (tPSource.v)
        {
            Delegate_140F319A0 tDelegate;
            tDelegate.pfnCall = sub_0000000140FE08E0;
            tDelegate.pObject = sub_00000001402DCFB0(pThis);
            sub_00000001408D2A70(tPSource.v->tListeners.aHandlers, &tDelegate);
        }
        sub_00000001405AD780(&pThis->tSource, *ppSource);
        tPSource.v = (Source_140FE0DB0*)pThis->tSource.pShared;
        if (tPSource.v)
        {
            bool b1 = tPSource.v->bFlag1, b2 = tPSource.v->bFlag2, b3 = tPSource.v->bFlag3, b4 = tPSource.v->bFlag4, b5 = tPSource.v->bFlag5;
            pThis->nFlags = MakeFlags(b1, b2, b3, b5, b4, true) | MakeFlags(b1, false, false, false, b4, true) << 16;
            Delegate_140F319A0 tDelegate;
            tDelegate.pfnCall = sub_0000000140FE08E0;
            tDelegate.pObject = sub_00000001402DCFB0(pThis);
            tPSource.v->tListeners.Add(tDelegate, tSlot.nIndex);
        }
    }
    sub_0000000140FE08E0(pThis);
}
