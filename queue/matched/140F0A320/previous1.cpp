#include <atomic>
extern "C" long _InterlockedIncrement(long volatile* p);
extern "C" long _InterlockedExchangeAdd(long volatile* p, long v);
extern "C" long _InterlockedExchange(long volatile* p, long v);
#pragma intrinsic(_InterlockedIncrement, _InterlockedExchangeAdd, _InterlockedExchange)
typedef void (*Free_00000001407EC470)(void* pMemory, int nFlags);
extern Free_00000001407EC470 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs the hook and this fallback are called with the same (pointer, 0) pair here; edx is zeroed for both

struct Shared_140F0A320
{
    virtual void Destroy(int nFlags);
    std::atomic<int> nRefs;
};
struct Ref_140F0A320
{
    Shared_140F0A320* p;
    Ref_140F0A320(const Ref_140F0A320& o) : p(o.p) { if (p) ++p->nRefs; }
    ~Ref_140F0A320()
    {
        if (p && p->nRefs-- == 1)
        {
            Shared_140F0A320* pShared = p;
            pShared->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pShared, 0);
            else
                sub_00000001407E3030(pShared, 0);
        }
    }
};

struct Item_140F0A320
{
    virtual void Slot0();
    virtual void Release();
    long volatile nRefs;
};

struct Span_140F0A320
{
    Item_140F0A320** pData;
    unsigned int nCount;
};

void sub_0000000140F0A160(Ref_140F0A320* pRef, Ref_140F0A320* pSource, Span_140F0A320* pItems);   // 0x0000000140F0A160
// iblis: differs this caller passes the source handle's address whole in rdx (mov rdx,rbx, a 64-bit move), with a counted copy of it and the item span

struct Owner_140F0A320
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Begin();                   // 0x18
    char pad08[0x2C - 0x08];
    long volatile nState;                   // 0x2C
    unsigned int nCountAndFlag;             // 0x30
    char pad34[4];
    Item_140F0A320** pHeap;                 // 0x38
    Item_140F0A320** Data() { return (int)nCountAndFlag < 0 ? pHeap : (Item_140F0A320**)(((unsigned long long)this + 0x3F) & ~7ull); }
    unsigned int Count() const { return nCountAndFlag & 0x7FFFFFFF; }
    void Flush(Ref_140F0A320* pSource);
};

// 0x0000000140F0A320
void Owner_140F0A320::Flush(Ref_140F0A320* pSource)
{
    if (nState & 0xC0000000)
        return;
    Begin();
    _InterlockedExchange(&nState, 0x80000001);
    Span_140F0A320 tItems;
    unsigned int nCount = Count();
    tItems.pData = Data();
    tItems.nCount = nCount;
    sub_0000000140F0A160(&Ref_140F0A320(*pSource), pSource, &tItems);
    unsigned int nRaw = nCountAndFlag;
    int nLeft = nRaw & 0x7FFFFFFF;
    Item_140F0A320** pEnd = ((int)nRaw < 0 ? pHeap : (Item_140F0A320**)(((unsigned long long)this + 0x3F) & ~7ull)) + nLeft;
    for (long long i = -(int)nLeft; i < 0; ++i)
    {
        Item_140F0A320* pItem = pEnd[i];
        if (pItem && _InterlockedExchangeAdd(&pItem->nRefs, -1) == 1)
            pItem->Release();
    }
    nCountAndFlag &= 0x80000000;
}
