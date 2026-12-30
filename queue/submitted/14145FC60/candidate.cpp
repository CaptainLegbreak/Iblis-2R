// iblis: std:c++17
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


struct String_1400357E0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;           // the top bit: the characters are in the local buffer
    char aBuffer[16];                           // 0x18

    __forceinline ~String_1400357E0()
    {
        if (!bNotOwned)
        {
            void* const pAllocation = pData;
            IAllocator_415AEB00* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
};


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
int sub_000000014144F570();   // 0x000000014144F570

struct ProtoString_14132B2C0;
struct Message_140BB0690;
struct Message_140BB7A90;
struct Message_14145F9B0;
struct Owner_14145FA60;
struct Object_141489FE0;
void sub_0000000140BB0690(Message_140BB0690* pThis, const ProtoString_14132B2C0* pValue);   // 0x0000000140BB0690
void sub_0000000140BB7A90(Message_140BB7A90* pThis, const ProtoString_14132B2C0* pValue);   // 0x0000000140BB7A90
void sub_000000014145F9B0(Message_14145F9B0* pThis, const ProtoString_14132B2C0* pValue);   // 0x000000014145F9B0
Object_141489FE0* sub_000000014145FA60(Owner_14145FA60* pOwner);   // 0x000000014145FA60

struct Program_141460F00
{
    char a00[0x30];
    unsigned int aHasBits[1];                   // 0x30
    const String_1400357E0* p38;                // 0x38
    const String_1400357E0* p40;                // 0x40

    __forceinline bool has_38() const { return (aHasBits[0] & 1) != 0; }
    __forceinline bool has_40() const { return (aHasBits[0] & 2) != 0; }
    __forceinline void set_38(const String_1400357E0& t) { sub_0000000140BB0690(reinterpret_cast<Message_140BB0690*>(this), reinterpret_cast<const ProtoString_14132B2C0*>(&t)); }
    __forceinline void set_40(const String_1400357E0& t) { sub_0000000140BB7A90(reinterpret_cast<Message_140BB7A90*>(this), reinterpret_cast<const ProtoString_14132B2C0*>(&t)); }
};
struct Context_141460F00
{
    char a00[0x30];
    unsigned int aHasBits[1];                   // 0x30
    const void* p38;                            // 0x38
    unsigned long long n40;                     // 0x40
    unsigned long long n48;                     // 0x48

    __forceinline bool has_40() const { return (aHasBits[0] & 2) != 0; }
    __forceinline bool has_48() const { return (aHasBits[0] & 4) != 0; }
    __forceinline bool has_user() const { return (aHasBits[0] & 0x200) != 0; }
    __forceinline bool has_program() const { return (aHasBits[0] & 0x1000) != 0; }
    __forceinline void clear_40() { aHasBits[0] &= ~2u;
        n40 = 0; }
    __forceinline void clear_48() { aHasBits[0] &= ~4u;
        n48 = 0; }
};
bool sub_0000000141460F00(const Context_141460F00& tContext);   // 0x0000000141460F00
void sub_00000001414610D0(Context_141460F00& tContext);   // 0x00000001414610D0

struct ISystem_14145FC60
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual String_1400357E0 GetName();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual String_1400357E0 GetId(void* pKey);
    virtual String_1400357E0 GetUser();
};
struct Config_1414526A0
{
    char a000[0x1E8];
    ISystem_14145FC60* pSystem;                 // 0x1E8
    char a1F0[8];
    void* pKey;                                 // 0x1F8
};
template <class T>
__forceinline void Exchange(T& a, T& b)
{
    T const t = a;
    a = b;
    b = t;
}
struct SharedPtr_14145FEC0
{
    Context_141460F00* pObject;                 // 0x00
    IRefCount* pRep;                            // 0x08

    __forceinline SharedPtr_14145FEC0(const SharedPtr_14145FEC0& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep && !pRep->TryAddRef())
            pObject = nullptr;
    }
    __forceinline ~SharedPtr_14145FEC0()
    {
        IRefCount* const p = pRep;
        if (p)
            p->Release();
    }
    __forceinline SharedPtr_14145FEC0& operator=(const SharedPtr_14145FEC0& t)
    {
        SharedPtr_14145FEC0 tCopy(t);
        Exchange(pObject, tCopy.pObject);
        for (int i = 0; i < 1; ++i)     // non-original: one round, which keeps this exchange after the one above
            Exchange(pRep, tCopy.pRep);
        return *this;
    }

};
struct Session_14145FAE0
{
    SharedPtr_14145FEC0 tMessage;               // 0x00
    const Config_1414526A0* pConfig;            // 0x10

    bool sub_000000014145FC60(const SharedPtr_14145FEC0& tNew);
};
__forceinline void Log_14145FC60()
{
    if (sub_000000014144F570())
        sub_000000014144F570();
}

// Completes a default context from the system, takes out what must not be set, and keeps it when it is valid.
// 0x000000014145FC60
bool Session_14145FAE0::sub_000000014145FC60(const SharedPtr_14145FEC0& tNew)
{
    if (tNew.pObject->has_program())
    {
        Program_141460F00* const pProgram = reinterpret_cast<Program_141460F00*>(sub_000000014145FA60(reinterpret_cast<Owner_14145FA60*>(tNew.pObject)));
        if (!pProgram->has_38() || pProgram->p38->nSize == 0)
        {
            const String_1400357E0 tId(pConfig->pSystem->GetId(pConfig->pKey));
            if (tId.nSize != 0)
                pProgram->set_38(tId);
        }
        if (!pProgram->has_40() || pProgram->p40->nSize == 0)
        {
            const String_1400357E0 tName(pConfig->pSystem->GetName());
            if (tName.nSize != 0)
                pProgram->set_40(tName);
        }
    }
    sub_00000001414610D0(*tNew.pObject);
    Context_141460F00* const pContext = tNew.pObject;
    if (!pContext->has_user() && pConfig->pSystem)
        sub_000000014145F9B0(reinterpret_cast<Message_14145F9B0*>(pContext), reinterpret_cast<const ProtoString_14132B2C0*>(&static_cast<const String_1400357E0&>(pConfig->pSystem->GetUser())));
    if (tNew.pObject->has_40())
    {
        Log_14145FC60();
        tNew.pObject->clear_40();
    }
    if (tNew.pObject->has_48())
    {
        Log_14145FC60();
        tNew.pObject->clear_48();
    }
    if (!sub_0000000141460F00(*tNew.pObject))
        return false;
    tMessage = tNew;
    return true;
}
