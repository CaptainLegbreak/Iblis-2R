typedef unsigned long long size_t;
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(size_t nSize, size_t nAlign);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct AllocatorVtbl
{
    void* pSlot0;
    void* (*pfnAllocate)(IAllocator_415AEB00* pThis, size_t nSize, size_t nAlign);
};
inline void* AllocPayload(size_t nSize)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    struct W_pVtbl_1 { AllocatorVtbl* v; }; W_pVtbl_1 w_pVtbl; w_pVtbl.v = *(AllocatorVtbl**)pAllocator;   // non-original: a one-member struct decides the register
    return w_pVtbl.v->pfnAllocate(pAllocator, nSize, 16);
}
extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct PayloadInfo_14113B180
{
    unsigned long long nSize;                       // 0x00
    unsigned long long nAlign;                      // 0x08
    bool bInline;                                   // 0x10
};
struct IPayload_14113B180
{
    virtual void Destroy(int nFlags);
    virtual void Unknown08();
    virtual void GetInfo(PayloadInfo_14113B180* pInfo);
    virtual void MoveTo(void* pWhere);
};
// Bit 0 set: the slot holds a heap pointer (1 alone is empty); clear: the object lives in the slot itself.
struct Slot_14113B180
{
    unsigned long long nValue;
    unsigned long long aInline[4];

    __forceinline IPayload_14113B180* Get() { return (*(unsigned char*)&nValue & 1) ? (IPayload_14113B180*)(nValue & ~1ull) : (IPayload_14113B180*)this; }
    __forceinline Slot_14113B180(Slot_14113B180&& tOther) : nValue(1) { Take(&tOther); }
    __forceinline void Take(Slot_14113B180* pOther)
    {
        IPayload_14113B180* pObject = pOther->Get();
        if (pObject)
        {
            PayloadInfo_14113B180 tInfo;
            pObject->GetInfo(&tInfo);
            if (tInfo.bInline)
            {
                const size_t& nSize = tInfo.nSize;
                const size_t& nAlign = tInfo.nAlign;
                if (nSize <= 0x28 && nAlign <= 8 || !(pOther->nValue & 1))
                {
                    void* pWhere;
                    if (nSize <= 0x28 && nAlign <= 8)
                        pWhere = this;
                    else
                        pWhere = AllocPayload(nSize);
                    if (pWhere != this)
                        nValue = (unsigned long long)pWhere | 1;
                    pObject->MoveTo(pWhere);
                    IPayload_14113B180* pOld = pOther->Get();
                    if (pOld)
                    {
                        pOld->Destroy(0);
                        sub_000000014005F1C0((Tagged14005F1C0*)pOther);
                    }
                    return;
                }
            }
            nValue = (unsigned long long)pOther->Get() | 1;
            pOther->nValue = 1;
        }
    }
};
struct ProtoString_1413B9650;
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern void* g_00000001417E1380[];   // 0x00000001417E1380
struct Message_0000000141227730
{
    void** pVtbl;                                   // 0x00
    void* internal_metadata;                        // 0x08
    unsigned int has_bits[1];                       // 0x10
    int nCachedSize;                                // 0x14
    unsigned int f_18;                              // 0x18
    unsigned int f_1C;                              // 0x1C
    ProtoString_1413B9650* f_20;                    // 0x20
    ProtoString_1413B9650* f_28;                    // 0x28

    __forceinline Message_0000000141227730(const Message_0000000141227730& t) : pVtbl(g_00000001417E1380), internal_metadata(nullptr)
    {
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        f_20 = pEmpty;
        f_28 = pEmpty;
        f_18 = 0;
        f_1C = 0;
        memset(has_bits, 0, sizeof(has_bits));
        MergeFrom(t);
    }
    void MergeFrom(const Message_0000000141227730& from);   // 0x0000000141227730
};
struct Entry_14113B180
{
    Message_0000000141227730 tMessage;              // 0x00
    Slot_14113B180 tCallback;                               // 0x30
    int n58;                                        // 0x58
    bool b5C;                                       // 0x5C

    Entry_14113B180(Entry_14113B180&& t);
};

// Move-constructs the entry: a fresh message merged from the source's, the callback taken over, then an int and a flag.
// 0x000000014113B180
Entry_14113B180::Entry_14113B180(Entry_14113B180&& t) : tMessage(t.tMessage), tCallback(static_cast<Slot_14113B180&&>(t.tCallback)), n58(t.n58), b5C(t.b5C)
{
}
