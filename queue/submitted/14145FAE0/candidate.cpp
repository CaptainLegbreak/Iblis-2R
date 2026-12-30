// iblis: std:c++17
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
template <class T>
struct Shared
{
    T* pObject;                             // 0x00
    IRefCount* pRep;                        // 0x08

    Shared(T* p, IRefCount* r) : pObject(p), pRep(r) {}
    __forceinline Shared(Shared&& t) : pObject(t.pObject), pRep(t.pRep)
    {
        t.pObject = nullptr;
        t.pRep = nullptr;
    }
    __forceinline ~Shared()
    {
        IRefCount* const pCount = pRep;
        if (pCount)
            pCount->Release();
    }
};
struct Message_0000000141489AA0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();

    void MergeFrom(const Message_0000000141489AA0& from);   // 0x0000000141489AA0
    __forceinline void CopyFrom(const Message_0000000141489AA0& from)
    {
        if (&from == this)
            return;
        Clear();
        MergeFrom(from);
    }
};
// A shared pointer whose count is read again after each call.
struct SharedPtr_14145FEC0
{
    Message_0000000141489AA0* pObject;                             // 0x00
    IRefCount* pRep;                        // 0x08

    __forceinline ~SharedPtr_14145FEC0()
    {
        if (pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
        {
            IRefCount* const p = pRep;
            p->Destroy();
            volatile long* const pn = &p->nWeaks;
            long nLeft = _InterlockedExchangeAdd(pn, -1);
            if (nLeft - 1 == 0)
                pRep->DeleteThis();
        }
    }
};
Shared<Message_0000000141489AA0> sub_00000001414512D0(const Message_0000000141489AA0& tFrom);   // 0x00000001414512D0
SharedPtr_14145FEC0 sub_000000014145FEC0();   // 0x000000014145FEC0

struct Config_1414526A0
{
    char a00[0x10];
    Message_0000000141489AA0 tMessage;      // 0x10
    char a18[0x228 - 0x18];

    Config_1414526A0(const Config_1414526A0& t);   // 0x00000001414526A0
};
extern const char g_00000001417306C0[];   // 0x00000001417306C0
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// The make_shared control block: counts, then the object in place.
struct Counts
{
    const void* pVtbl;                      // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0c

    __forceinline Counts() { nUses = 1; nWeaks = 1; pVtbl = g_00000001417306C0; }
};
struct ConfigBlock : Counts
{
    Config_1414526A0 tObject;               // 0x10

    __forceinline ConfigBlock(const Config_1414526A0& t) : Counts(), tObject(t) {}
};
__forceinline Shared<Config_1414526A0> MakeConfig(const Config_1414526A0& t)
{
    ConfigBlock* const pBlock = new (GetAllocator()->Allocate(sizeof(ConfigBlock), 0x10)) ConfigBlock(t);
    return Shared<Config_1414526A0>(&pBlock->tObject, reinterpret_cast<IRefCount*>(pBlock));
}

template<class T> __forceinline T&& Move(T&& t) { return static_cast<T&&>(t); }
struct Session_14145FAE0
{
    Shared<Message_0000000141489AA0> tMessage;   // 0x00
    Shared<Config_1414526A0> tConfig;            // 0x10

    void sub_000000014145FC60(const SharedPtr_14145FEC0& tNew);   // 0x000000014145FC60
    Session_14145FAE0(const Config_1414526A0& tFrom);
};

// Keeps copies of the settings and of their message, and applies a copy of the message.
// 0x000000014145FAE0
Session_14145FAE0::Session_14145FAE0(const Config_1414526A0& tFrom)
    : tMessage(Move(sub_00000001414512D0(tFrom.tMessage))), tConfig(MakeConfig(tFrom))
{
    SharedPtr_14145FEC0 tNew = sub_000000014145FEC0();
    tNew.pObject->CopyFrom(*tMessage.pObject);
    sub_000000014145FC60(tNew);
}
