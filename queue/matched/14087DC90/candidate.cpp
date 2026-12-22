extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string with a 64-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_14087DC90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x40];                     // 0x18

    String_14087DC90()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = (long long)0x800000000000003Full;
        *pData = 0;
    }
    ~String_14087DC90()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};
// The move assignment's own string type; this unit's 64-character string is moved through it.
struct String_140088E90
{
    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};

class RefCount_0000000140847080
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};

// A weak reference.
struct Weak_14087DC90
{
    void* pObject;                          // 0x00
    RefCount_0000000140847080* pRefCount;   // 0x08

    Weak_14087DC90() : pObject(nullptr), pRefCount(nullptr) {}
    ~Weak_14087DC90()
    {
        if (pRefCount)
        {
            RefCount_0000000140847080* p = pRefCount;
            const long nLeft = _InterlockedExchangeAdd(&p->nWeaks, -1);
            if (nLeft - 1 == 0)
                p->DeleteThis();
        }
    }
    static __forceinline void Release(RefCount_0000000140847080* p)
    {
        if (p && _InterlockedExchangeAdd(&p->nWeaks, -1) == 1)
            p->DeleteThis();
    }
    Weak_14087DC90& operator=(Weak_14087DC90&& t)
    {
        void* pNewObject = t.pObject;
        RefCount_0000000140847080* pNewCount = t.pRefCount;
        t.pRefCount = nullptr;
        RefCount_0000000140847080* pOld = pRefCount;
        pObject = pNewObject;
        pRefCount = pNewCount;
        Release(pOld);
        return *this;
    }
};

struct Component_14087DC90
{
    int n00;                                // 0x00
    String_14087DC90 sName;                 // 0x08
    Weak_14087DC90 tRef;                    // 0x60

    Component_14087DC90() : n00(-1) {}
    Component_14087DC90& operator=(Component_14087DC90&& t)
    {
        n00 = t.n00;
        reinterpret_cast<String_140088E90*>(&sName)->MoveFrom(reinterpret_cast<String_140088E90&>(t.sName));
        tRef = static_cast<Weak_14087DC90&&>(t.tRef);
        return *this;
    }
};

struct Registry_14087DC90;
struct Listener_14087DC90
{
    void (*pfnNotify)(void* pContext, Registry_14087DC90* pRegistry, unsigned int nEntity);
    void* pContext;
};

// entt-style storage: sparse pages of 256 packed indices, the components, and the listeners told of an update.
struct Storage_14087DC90
{
    void* pVtbl;                            // 0x00
    unsigned int** pSparse;                 // 0x08
    char pad10[0x38 - 0x10];
    Component_14087DC90* pPayload;          // 0x38
    char pad40[0x80 - 0x40];
    Listener_14087DC90* pListenersBegin;    // 0x80
    Listener_14087DC90* pListenersEnd;      // 0x88

    Component_14087DC90& Get(unsigned int nEntity) { return pPayload[pSparse[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]]; }
    Component_14087DC90& Reset(Registry_14087DC90* pRegistry, unsigned int nEntity);
};

// Resets the entity's component to its default, tells the update listeners and returns the component.
// 0x000000014087DC90
Component_14087DC90& Storage_14087DC90::Reset(Registry_14087DC90* pRegistry, unsigned int nEntity)
{
    Component_14087DC90& tComponent = Get(nEntity);
    tComponent = Component_14087DC90();
    Listener_14087DC90* pEnd = pListenersEnd;
    for (Listener_14087DC90* p = pListenersBegin; p != pEnd; ++p)
        p->pfnNotify(p->pContext, pRegistry, nEntity);
    return Get(nEntity);
}
