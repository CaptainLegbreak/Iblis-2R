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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Object_00000001409A2FA0;
void sub_0000000140855A40(Object_00000001409A2FA0* pThis);   // 0x0000000140855A40

struct Object_88BA30;
Object_88BA30*sub_000000014088BA30(Object_88BA30*p,unsigned int flags); // 0x000000014088BA30

extern const char g_0000000141759A20[];   // 0x0000000141759A20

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

struct SharedRef_140856810
{
    void* pObject;                              // 0x00
    RefCount_000000014006C010* pRefCount;      // 0x08

    ~SharedRef_140856810()
    {
        RefCount_000000014006C010* pCount = pRefCount;
        if (pCount)
            pCount->Release();
    }
};

// Owns an Object_88BA30, deleted through its deleting destructor.
struct OwnedA_140856810
{
    Object_88BA30* p;

    ~OwnedA_140856810()
    {
        if (p)
            sub_000000014088BA30(p, 1);
    }
};

// Owns an Object_9A2FA0: destructor, then the allocator frees it.
struct OwnedB_140856810
{
    Object_00000001409A2FA0* p;

    ~OwnedB_140856810()
    {
        Object_00000001409A2FA0* pObject = p;
        if (pObject)
        {
            sub_0000000140855A40(pObject);
            GetAllocator()->Free(pObject);
        }
    }
};

struct Object_140856810
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x10 - 0x08];
    SharedRef_140856810 tShared;            // 0x10
    OwnedA_140856810 tA;                    // 0x20
    OwnedB_140856810 tB;                    // 0x28

    ~Object_140856810();
};

// 0x0000000140856810
Object_140856810::~Object_140856810()
{
    pVtbl = g_0000000141759A20;
    _ReadWriteBarrier();
}
