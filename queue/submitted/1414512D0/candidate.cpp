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
struct String
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    __forceinline String()
    {
        nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000Full;
        *pData = 0;
    }
};
struct Message_0000000141489AA0
{
    const void* pVtbl;                      // 0x00
    String tName;                           // 0x08
    char a30[0xa8 - 0x30];

    __forceinline Message_0000000141489AA0(const Message_0000000141489AA0& t);
    void MergeFrom(const Message_0000000141489AA0& from);   // 0x0000000141489AA0
};
struct Object_14133A700;
void sub_0000000141488190(Object_14133A700* pObject);   // 0x0000000141488190
// iblis: differs this unit's own view of the types; same registers and sizes
extern const char g_0000000141645AF8[];   // 0x0000000141645AF8
extern const char g_00000001417339E8[];   // 0x00000001417339E8
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

__forceinline Message_0000000141489AA0::Message_0000000141489AA0(const Message_0000000141489AA0& t) : pVtbl(g_00000001417339E8)
{
    sub_0000000141488190(reinterpret_cast<Object_14133A700*>(this));
    MergeFrom(t);
}
struct Counts
{
    const void* pVtbl;                      // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0c

    __forceinline Counts() { nUses = 1; nWeaks = 1; pVtbl = g_0000000141645AF8; }
};
// The make_shared control block: counts, then the object in place.
struct MessageBlock : Counts
{
    Message_0000000141489AA0 tObject;       // 0x10

    __forceinline MessageBlock(const Message_0000000141489AA0& t) : Counts(), tObject(t) {}
};
template <class T>
struct Shared
{
    T* pObject;                             // 0x00
    IRefCount* pRep;                        // 0x08

    Shared(T* p, IRefCount* r) : pObject(p), pRep(r) {}
    ~Shared();
};

// make_shared: a copy of the message in its control block.
// 0x00000001414512D0
Shared<Message_0000000141489AA0> sub_00000001414512D0(const Message_0000000141489AA0& tFrom)
{
    MessageBlock* const pBlock = new (GetAllocator()->Allocate(sizeof(MessageBlock), 0x10)) MessageBlock(tFrom);
    return Shared<Message_0000000141489AA0>(&pBlock->tObject, reinterpret_cast<IRefCount*>(pBlock));
}
