typedef unsigned long long size_t;
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(size_t nSize, size_t nAlign);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct AllocatorVtbl
{
    void* pSlot0;
    void* (*pfnAllocate)(IAllocator_415AEB00* pThis, size_t nSize, size_t nAlign);
};
inline void* AllocPayload(size_t nSize)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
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
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct PayloadInfo_1410B6B40
{
    unsigned long long nSize;                       // 0x00
    unsigned long long nAlign;                      // 0x08
    bool bInline;                                   // 0x10
};
struct IPayload_1410B6B40
{
    virtual void Destroy(int nFlags);
    virtual void Unknown08();
    virtual void GetInfo(PayloadInfo_1410B6B40* pInfo);
    virtual void MoveTo(void* pWhere);
};
// Bit 0 set: the slot holds a heap pointer (1 alone is empty); clear: the object lives in the slot itself.
struct Slot_1410B6B40
{
    unsigned long long nValue;
    unsigned long long aInline[4];

    __forceinline IPayload_1410B6B40* Get() { return (*(unsigned char*)&nValue & 1) ? (IPayload_1410B6B40*)(nValue & ~1ull) : (IPayload_1410B6B40*)this; }
    __forceinline Slot_1410B6B40(Slot_1410B6B40&& tOther) : nValue(1) { Take(&tOther); }
    __forceinline void Take(Slot_1410B6B40* pOther)
    {
        IPayload_1410B6B40* pObject = pOther->Get();
        if (pObject)
        {
            PayloadInfo_1410B6B40 tInfo;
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
                    IPayload_1410B6B40* pOld = pOther->Get();
                    if (pOld)
                    {
                        pOld->Destroy(0);
                        sub_000000014005EF70((Tagged14005F1C0*)pOther);
                    }
                    return;
                }
            }
            nValue = (unsigned long long)pOther->Get() | 1;
            pOther->nValue = 1;
        }
    }
};
struct ProtoString_14132B2C0;
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
extern void* g_00000001416F3CA0[];   // 0x00000001416F3CA0
struct Message_00000001411A2EC0
{
    void** pVtbl;                                   // 0x00
    void* internal_metadata;                        // 0x08
    unsigned int has_bits[1];                       // 0x10
    int nCachedSize;                                // 0x14
    unsigned int f_18;                              // 0x18
    unsigned int f_1C;                              // 0x1C
    ProtoString_14132B2C0* f_20;                    // 0x20
    ProtoString_14132B2C0* f_28;                    // 0x28

    __forceinline Message_00000001411A2EC0(const Message_00000001411A2EC0& t) : pVtbl(g_00000001416F3CA0), internal_metadata(nullptr)
    {
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        f_20 = pEmpty;
        f_28 = pEmpty;
        f_18 = 0;
        f_1C = 0;
        memset(has_bits, 0, sizeof(has_bits));
        MergeFrom(t);
    }
    void MergeFrom(const Message_00000001411A2EC0& from);   // 0x00000001411A2EC0
};
struct Entry_1410B6B40
{
    Message_00000001411A2EC0 tMessage;              // 0x00
    Slot_1410B6B40 tCallback;                               // 0x30
    int n58;                                        // 0x58
    bool b5C;                                       // 0x5C

    Entry_1410B6B40(Entry_1410B6B40&& t);
};

// Move-constructs the entry: a fresh message merged from the source's, the callback taken over, then an int and a flag.
// 0x00000001410B6B40
Entry_1410B6B40::Entry_1410B6B40(Entry_1410B6B40&& t) : tMessage(t.tMessage), tCallback(static_cast<Slot_1410B6B40&&>(t.tCallback)), n58(t.n58), b5C(t.b5C)
{
}
