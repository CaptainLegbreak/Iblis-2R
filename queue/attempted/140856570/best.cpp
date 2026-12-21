extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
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
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct Object_00000001409A2FA0;
void sub_0000000140855A40(Object_00000001409A2FA0* pObject);   // 0x0000000140855A40
void sub_000000014088AD40(void** ppObj);   // 0x000000014088AD40
void sub_00000001401AE0F0(void* pObject);   // 0x00000001401AE0F0
extern const char g_0000000141759B90[];   // 0x0000000141759B90

struct Pair_140856570
{
    void* p00;
    void* p08;
};

struct Owner_140856570
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x20 - 0x08];
    Pair_140856570 aPairs[3];               // 0x20
    char unk0x50[0xB0 - 0x50];
    void* apRefs[3];                        // 0xB0
    Object_00000001409A2FA0* pObject;       // 0xC8

    ~Owner_140856570();
};

// Destructor: deletes the object at 0xC8, then destroys the reference and pair arrays.
// 0x0000000140856570
Owner_140856570::~Owner_140856570()
{
    pVtbl = g_0000000141759B90;
    _ReadWriteBarrier();
    void** ppRef = &apRefs[3];
    Object_00000001409A2FA0* p = pObject;
    if (p)
    {
        sub_0000000140855A40(p);
        GetAllocator()->Free(p);
    }
    for (long long n = 3; n; --n)
        sub_000000014088AD40(--ppRef);
    Pair_140856570* pPair = &aPairs[3];
    for (long long n = 3; n; --n)
        sub_00000001401AE0F0(--pPair);
}
