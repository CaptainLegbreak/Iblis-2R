extern "C" long _InterlockedDecrement(long volatile*);
#pragma intrinsic(_InterlockedDecrement)
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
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

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Object_0000000140930360;
void sub_00000001407E4890(Object_0000000140930360* pThis);   // 0x00000001407E4890

struct Object_88BA30;
Object_88BA30*sub_000000014081A630(Object_88BA30*p,unsigned int flags); // 0x000000014081A630

extern const char g_000000014166C898[];   // 0x000000014166C898

class RefCount_000000014006C010
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) - 1 == 0)
        {
            Destroy();
            long n = _InterlockedExchangeAdd(&nWeaks, -1);
            n -= 1;
            if (!n)
                DeleteThis();
        }
    }

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct SharedRef_1407E5660
{
    void* pObject;                              // 0x00
    RefCount_000000014006C010* pRefCount;      // 0x08

    ~SharedRef_1407E5660()
    {
        RefCount_000000014006C010* pCount = pRefCount;
        if (pCount)
            pCount->Release();
    }
};

// Owns an Object_88BA30, deleted through its deleting destructor.
struct OwnedA_1407E5660
{
    Object_88BA30* p;

    ~OwnedA_1407E5660()
    {
        if (p)
            sub_000000014081A630(p, 1);
    }
};

// Owns an Object_9A2FA0: destructor, then the allocator frees it.
struct OwnedB_1407E5660
{
    Object_0000000140930360* p;

    ~OwnedB_1407E5660()
    {
        Object_0000000140930360* pObject = p;
        if (pObject)
        {
            sub_00000001407E4890(pObject);
            GetAllocator()->Free(pObject);
        }
    }
};

struct Object_1407E5660
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x10 - 0x08];
    SharedRef_1407E5660 tShared;            // 0x10
    OwnedA_1407E5660 tA;                    // 0x20
    OwnedB_1407E5660 tB;                    // 0x28

    ~Object_1407E5660();
};

// 0x00000001407E5660
Object_1407E5660::~Object_1407E5660()
{
    pVtbl = g_000000014166C898;
    _ReadWriteBarrier();
}
