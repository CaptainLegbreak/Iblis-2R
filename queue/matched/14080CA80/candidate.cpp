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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string with a 64-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_14080CA80
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x40];                     // 0x18

    String_14080CA80()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = (long long)0x800000000000003Full;
        *pData = 0;
    }
    ~String_14080CA80()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
// The move assignment's own string type; this unit's 64-character string is moved through it.
struct String_14007A040
{
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};

class RefCount_00000001407D5F40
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
struct Weak_14080CA80
{
    void* pObject;                          // 0x00
    RefCount_00000001407D5F40* pRefCount;   // 0x08

    Weak_14080CA80() : pObject(nullptr), pRefCount(nullptr) {}
    ~Weak_14080CA80()
    {
        if (pRefCount)
        {
            RefCount_00000001407D5F40* p = pRefCount;
            const long nLeft = _InterlockedExchangeAdd(&p->nWeaks, -1);
            if (nLeft - 1 == 0)
                p->DeleteThis();
        }
    }
    static __forceinline void Release(RefCount_00000001407D5F40* p)
    {
        if (p && _InterlockedExchangeAdd(&p->nWeaks, -1) == 1)
            p->DeleteThis();
    }
    Weak_14080CA80& operator=(Weak_14080CA80&& t)
    {
        void* pNewObject = t.pObject;
        RefCount_00000001407D5F40* pNewCount = t.pRefCount;
        t.pRefCount = nullptr;
        RefCount_00000001407D5F40* pOld = pRefCount;
        pObject = pNewObject;
        pRefCount = pNewCount;
        Release(pOld);
        return *this;
    }
};

struct Component_14080CA80
{
    int n00;                                // 0x00
    String_14080CA80 sName;                 // 0x08
    Weak_14080CA80 tRef;                    // 0x60

    Component_14080CA80() : n00(-1) {}
    Component_14080CA80& operator=(Component_14080CA80&& t)
    {
        n00 = t.n00;
        reinterpret_cast<String_14007A040*>(&sName)->MoveFrom(reinterpret_cast<String_14007A040&>(t.sName));
        tRef = static_cast<Weak_14080CA80&&>(t.tRef);
        return *this;
    }
};

struct Registry_14080CA80;
struct Listener_14080CA80
{
    void (*pfnNotify)(void* pContext, Registry_14080CA80* pRegistry, unsigned int nEntity);
    void* pContext;
};

// entt-style storage: sparse pages of 256 packed indices, the components, and the listeners told of an update.
struct Storage_14080CA80
{
    void* pVtbl;                            // 0x00
    unsigned int** pSparse;                 // 0x08
    char pad10[0x38 - 0x10];
    Component_14080CA80* pPayload;          // 0x38
    char pad40[0x80 - 0x40];
    Listener_14080CA80* pListenersBegin;    // 0x80
    Listener_14080CA80* pListenersEnd;      // 0x88

    Component_14080CA80& Get(unsigned int nEntity) { return pPayload[pSparse[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]]; }
    Component_14080CA80& Reset(Registry_14080CA80* pRegistry, unsigned int nEntity);
};

// Resets the entity's component to its default, tells the update listeners and returns the component.
// 0x000000014080CA80
Component_14080CA80& Storage_14080CA80::Reset(Registry_14080CA80* pRegistry, unsigned int nEntity)
{
    Component_14080CA80& tComponent = Get(nEntity);
    tComponent = Component_14080CA80();
    Listener_14080CA80* pEnd = pListenersEnd;
    for (Listener_14080CA80* p = pListenersBegin; p != pEnd; ++p)
        p->pfnNotify(p->pContext, pRegistry, nEntity);
    return Get(nEntity);
}
