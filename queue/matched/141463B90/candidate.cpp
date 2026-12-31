// iblis: std:c++17
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }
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

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
struct IRefCount
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0c

    __forceinline void ReleaseWeak()
    {
        volatile long* const pn = &nWeaks;
        long nLeft = _InterlockedExchangeAdd(pn, -1);
        if (nLeft - 1 == 0)
            DeleteThis();
    }
    __forceinline void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            ReleaseWeak();
        }
    }
};
struct ProtoString_14132B2C0;
struct Message_140BB7A90;
struct Message_140BB7B40;
struct Owner_141463920;
struct Message_141463920;
struct Context_141460F00;
void sub_0000000140BB7A90(Message_140BB7A90* pThis, const ProtoString_14132B2C0* pValue);   // 0x0000000140BB7A90
void sub_0000000140BB7B40(Message_140BB7B40* pThis, const ProtoString_14132B2C0* pValue);   // 0x0000000140BB7B40
Message_141463920* sub_0000000141463920(Owner_141463920* p);   // 0x0000000141463920
void sub_00000001414610D0(Context_141460F00& tContext);   // 0x00000001414610D0
unsigned long long sub_00000001414703B0(unsigned long long nSize);   // 0x00000001414703B0
extern const char g_0000000141645AF8[];   // 0x0000000141645AF8

struct Message_0000000141489AA0
{
    virtual void Delete(unsigned int nFlags);
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
    char a08[0x28];
    unsigned int aHasBits[1];                   // 0x30
    char a34[0x6C];
    int nA0;                                    // 0xA0

    void MergeFrom(const Message_0000000141489AA0& from);   // 0x0000000141489AA0
    __forceinline void CopyFrom(const Message_0000000141489AA0& from)
    {
        if (&from == this)
            return;
        Clear();
        MergeFrom(from);
    }
    __forceinline void clear_a0()
    {
        nA0 = 0;
        aHasBits[0] &= ~0x40u;
    }
};
struct Envelope_14149E460
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual int ByteSize();
    char a08[0x58];

    Envelope_14149E460();   // 0x000000014149E460
    __forceinline Message_0000000141489AA0* mutable_context() { return reinterpret_cast<Message_0000000141489AA0*>(sub_0000000141463920(reinterpret_cast<Owner_141463920*>(this))); }
    __forceinline void set_40(const ProtoString_14132B2C0& t) { sub_0000000140BB7A90(reinterpret_cast<Message_140BB7A90*>(this), &t); }
    __forceinline void set_48(const ProtoString_14132B2C0& t) { sub_0000000140BB7B40(reinterpret_cast<Message_140BB7B40*>(this), &t); }
};
struct Counts
{
    const void* pVtbl;                          // 0x00
    long nUses;                                 // 0x08
    long nWeaks;                                // 0x0c

    __forceinline Counts() { nUses = 1; nWeaks = 1; pVtbl = g_0000000141645AF8; }
};
// The make_shared control block: counts, then the object in place.
struct EnvelopeBlock : Counts
{
    Envelope_14149E460 tObject;                 // 0x10

    __forceinline EnvelopeBlock() : Counts(), tObject() {}
};
template <class T>
struct Shared
{
    T* pObject;                                 // 0x00
    IRefCount* pRep;                            // 0x08

    __forceinline Shared(T* p, IRefCount* r) : pObject(p), pRep(r) {}
    Shared(const Shared& t);
    __forceinline ~Shared()
    {
        IRefCount* const pCount = pRep;
        pCount->Release();
    }
};
__forceinline Shared<Envelope_14149E460> MakeEnvelope()
{
    EnvelopeBlock* const pBlock = new (GetAllocator()->Allocate(sizeof(EnvelopeBlock), 0x10)) EnvelopeBlock();
    return Shared<Envelope_14149E460>(&pBlock->tObject, reinterpret_cast<IRefCount*>(pBlock));
}
// A message that may be missing.
struct OptionalMessage_141463B90
{
    alignas(8) char aValue[0xA8];               // 0x00
    bool bHas;                                  // 0xA8

    __forceinline OptionalMessage_141463B90() : bHas(false) {}
    __forceinline Message_0000000141489AA0& Get() { return reinterpret_cast<Message_0000000141489AA0&>(aValue); }
    __forceinline ~OptionalMessage_141463B90()
    {
        if (bHas)
            Get().Delete(0);
    }
};
__forceinline Shared<Envelope_14149E460> Wrap_141463B90(const ProtoString_14132B2C0& tName, const ProtoString_14132B2C0& tVersion, const Message_0000000141489AA0& tContext, OptionalMessage_141463B90& tMore)
{
    Shared<Envelope_14149E460> tEnvelope(MakeEnvelope());
    tEnvelope.pObject->mutable_context()->CopyFrom(tContext);
    if (tMore.bHas)
    {
        tEnvelope.pObject->mutable_context()->MergeFrom(tMore.Get());
        sub_00000001414610D0(reinterpret_cast<Context_141460F00&>(*tEnvelope.pObject->mutable_context()));
    }
    tEnvelope.pObject->mutable_context()->clear_a0();
    tEnvelope.pObject->set_40(tName);
    tEnvelope.pObject->set_48(tVersion);
    return tEnvelope;
}
__forceinline unsigned long long Framed(unsigned long long n) { return n + sub_00000001414703B0(n); }

// The size of an empty message with this context, as it goes out.
// 0x0000000141463B90
unsigned long long sub_0000000141463B90(const ProtoString_14132B2C0& tName, const ProtoString_14132B2C0& tVersion, const Message_0000000141489AA0& tContext)
{
    return Framed(Wrap_141463B90(tName, tVersion, tContext, static_cast<OptionalMessage_141463B90&>(OptionalMessage_141463B90())).pObject->ByteSize()) + 14;
}
