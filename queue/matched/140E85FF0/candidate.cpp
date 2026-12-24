#include <atomic>
extern "C" long _InterlockedIncrement(long volatile* p);
extern "C" long _InterlockedExchangeAdd(long volatile* p, long v);
extern "C" long _InterlockedExchange(long volatile* p, long v);
#pragma intrinsic(_InterlockedIncrement, _InterlockedExchangeAdd, _InterlockedExchange)
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs the hook and this fallback are called with the same (pointer, 0) pair here; edx is zeroed for both

struct Shared_140E85FF0
{
    virtual void Destroy(int nFlags);
    std::atomic<int> nRefs;
};
struct Ref_140E85FF0
{
    Shared_140E85FF0* p;
    Ref_140E85FF0(const Ref_140E85FF0& o) : p(o.p) { if (p) ++p->nRefs; }
    ~Ref_140E85FF0()
    {
        if (p && p->nRefs-- == 1)
        {
            Shared_140E85FF0* pShared = p;
            pShared->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(pShared, 0);
            else
                sub_0000000140771F10(pShared, 0);
        }
    }
};

struct Item_140E85FF0
{
    virtual void Slot0();
    virtual void Release();
    long volatile nRefs;
};

struct Span_140E85FF0
{
    Item_140E85FF0** pData;
    unsigned int nCount;
};

void sub_0000000140E85E30(Ref_140E85FF0* pRef, Ref_140E85FF0* pSource, Span_140E85FF0* pItems);   // 0x0000000140E85E30
// iblis: differs this caller passes the source handle's address whole in rdx (mov rdx,rbx, a 64-bit move), with a counted copy of it and the item span

struct Owner_140E85FF0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Begin();                   // 0x18
    char pad08[0x2C - 0x08];
    long volatile nState;                   // 0x2C
    unsigned int nCountAndFlag;             // 0x30
    char pad34[4];
    Item_140E85FF0** pHeap;                 // 0x38
    Item_140E85FF0** Data() { return (int)nCountAndFlag < 0 ? pHeap : (Item_140E85FF0**)(((unsigned long long)this + 0x3F) & ~7ull); }
    unsigned int Count() const { return nCountAndFlag & 0x7FFFFFFF; }
    void Flush(Ref_140E85FF0* pSource);
};

// 0x0000000140E85FF0
void Owner_140E85FF0::Flush(Ref_140E85FF0* pSource)
{
    if (nState & 0xC0000000)
        return;
    Begin();
    _InterlockedExchange(&nState, 0x80000001);
    Span_140E85FF0 tItems;
    unsigned int nCount = Count();
    tItems.pData = Data();
    tItems.nCount = nCount;
    sub_0000000140E85E30(&Ref_140E85FF0(*pSource), pSource, &tItems);
    unsigned int nRaw = nCountAndFlag;
    int nLeft = nRaw & 0x7FFFFFFF;
    Item_140E85FF0** pEnd = ((int)nRaw < 0 ? pHeap : (Item_140E85FF0**)(((unsigned long long)this + 0x3F) & ~7ull)) + nLeft;
    for (long long i = -(int)nLeft; i < 0; ++i)
    {
        Item_140E85FF0* pItem = pEnd[i];
        if (pItem && _InterlockedExchangeAdd(&pItem->nRefs, -1) == 1)
            pItem->Release();
    }
    nCountAndFlag &= 0x80000000;
}
