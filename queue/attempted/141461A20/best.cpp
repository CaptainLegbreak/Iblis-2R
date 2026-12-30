// iblis: std:c++17
#include <iso646.h>
extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedCompareExchange(long volatile* pTarget, long nValue, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
struct IRefCount
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                        // 0x08
    volatile long nWeaks;                       // 0x0c

    // Takes a use, unless the last one is gone.
    __forceinline bool TryAddRef()
    {
        long n = nUses;
        while (n)
        {
            const long nSeen = _InterlockedCompareExchange(&nUses, n + 1, n);
            if (nSeen == n)
                return true;
            n = nSeen;
        }
        return false;
    }
    __forceinline void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            volatile long* const pn = &nWeaks;
            long nLeft = _InterlockedExchangeAdd(pn, -1);
            if (nLeft - 1 == 0)
                DeleteThis();
        }
    }
};
__forceinline long Drop(volatile long* const pn) { return _InterlockedExchangeAdd(pn, -1); }
int sub_000000014144F570();   // 0x000000014144F570
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
struct String_141461A20
{
    const char* pData;                          // 0x00
    unsigned long long nSize;                   // 0x08
};
struct Host_141461A20
{
    char a00[0x30];
    unsigned int aHasBits[1];                   // 0x30
    const String_141461A20* pHostId;            // 0x38

    __forceinline bool has_host_id() const { return (aHasBits[0] & 1) != 0; }
    __forceinline const String_141461A20& host_id() const { return *pHostId; }
};
struct Message_0000000141489AA0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
    virtual bool IsInitialized() const;

    char a08[0x28];
    unsigned int aHasBits[1];                   // 0x30
    const void* p38;                            // 0x38
    unsigned long long n40;                     // 0x40
    unsigned long long n48;                     // 0x48
    const Host_141461A20* pHost;                // 0x50

    __forceinline bool has_40() const { return (aHasBits[0] & 2) != 0; }
    __forceinline bool has_48() const { return (aHasBits[0] & 4) != 0; }
    __forceinline bool has_host() const { return (aHasBits[0] & 8) != 0; }
    __forceinline const Host_141461A20& host() const;
    __forceinline void clear_40() { aHasBits[0] &= ~2u;
        n40 = 0; }
    __forceinline void clear_48() { aHasBits[0] &= ~4u;
        n48 = 0; }
    void MergeFrom(const Message_0000000141489AA0& from);   // 0x0000000141489AA0
    __forceinline void CopyFrom(const Message_0000000141489AA0& from)
    {
        if (&from == this)
            return;
        Clear();
        MergeFrom(from);
    }
};
struct Deletable_0000000141482FB0;
extern Deletable_0000000141482FB0* Context_default_instance_;   // 0x0000000141D22130
__forceinline const Host_141461A20& Message_0000000141489AA0::host() const
{
    return pHost ? *pHost : *reinterpret_cast<const Message_0000000141489AA0*>(Context_default_instance_)->pHost;
}
struct Context_141460F00;
bool sub_0000000141460F00(const Context_141460F00& tContext);   // 0x0000000141460F00
void sub_00000001414610D0(Context_141460F00& tContext);   // 0x00000001414610D0
struct Message_1412B43E0;
void sub_0000000141461300(Message_1412B43E0* pContext);   // 0x0000000141461300
struct Options_141461A20
{
    bool b00;                                   // 0x00
    char a01[0xf];
    Message_0000000141489AA0 tContext;          // 0x10
};
void sub_00000001414614B0(const Options_141461A20& tOptions, Message_0000000141489AA0& tContext, bool b);   // 0x00000001414614B0
// A shared pointer whose count is read again after each call.
struct SharedPtr_14145FEC0
{
    Message_0000000141489AA0* pObject;          // 0x00
    IRefCount* pRep;                            // 0x08

    __forceinline SharedPtr_14145FEC0(const SharedPtr_14145FEC0& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep && !pRep->TryAddRef())
            pObject = nullptr;
    }
    __forceinline ~SharedPtr_14145FEC0()
    {
        if (pRep && Drop(&pRep->nUses) == 1)
        {
            IRefCount* const p = pRep;
            p->Destroy();
            long nLeft = Drop(&p->nWeaks);
            if (nLeft - 1 == 0)
                pRep->DeleteThis();
        }
    }
};
SharedPtr_14145FEC0 sub_000000014145FEC0();   // 0x000000014145FEC0
__forceinline void Log_141461A20()
{
    if (sub_000000014144F570())
        sub_000000014144F570();
}
__forceinline void Log_141461A20(const char* szMessage)
{
    if (sub_000000014144F570() && sub_000000014144F570() <= 4)
        sub_0000000140B57020("Telemetry", 4, "<>", 0, szMessage);
}
struct Result_141461A20
{
    SharedPtr_14145FEC0 tContext;               // 0x00
    bool bValid;                                // 0x10

    __forceinline Result_141461A20(const SharedPtr_14145FEC0& t, bool b) : tContext(t), bValid(b) {}
};
// Makes the context that every message starts from; not valid when something that must be there is missing.
// 0x0000000141461A20
Result_141461A20 sub_0000000141461A20(const Options_141461A20& tOptions)
{
    const SharedPtr_14145FEC0 tNew(sub_000000014145FEC0());
    Message_0000000141489AA0& tContext = *tNew.pObject;
    tContext.CopyFrom(tOptions.tContext);
    if (!sub_0000000141460F00(reinterpret_cast<const Context_141460F00&>(tContext)))
    {
        Log_141461A20("CreateDefaultContext failed in call to CheckContextProgram");
        return Result_141461A20(tNew, false);
    }
    sub_0000000141461300(reinterpret_cast<Message_1412B43E0*>(&tContext));
    sub_00000001414614B0(tOptions, tContext, tOptions.b00);
    if (!tContext.has_host() or !tContext.host().has_host_id() or tContext.host().host_id().nSize == 0)
    {
        Log_141461A20("CreateDefaultContext failed to create 'host_id'.");
        return Result_141461A20(tNew, false);
    }
    sub_00000001414610D0(reinterpret_cast<Context_141460F00&>(tContext));
    if (tContext.has_40())
    {
        Log_141461A20();
        tContext.clear_40();
    }
    if (tContext.has_48())
    {
        Log_141461A20();
        tContext.clear_48();
    }
    if (!tContext.IsInitialized())
    {
        Log_141461A20();
        return Result_141461A20(tNew, false);
    }
    return Result_141461A20(tNew, true);
}
