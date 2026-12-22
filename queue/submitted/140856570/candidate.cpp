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
void sub_0000000140855A40(Object_00000001409A2FA0* pObject);   // 0x0000000140855A40
void sub_000000014088AD40(void** ppObj);   // 0x000000014088AD40
void sub_00000001401AE0F0(void* pObject);   // 0x00000001401AE0F0
// iblis: differs this unit's own types for the same values
extern const char g_0000000141759B90[];   // 0x0000000141759B90

struct Pair_140856570
{
    void* p00;
    void* p08;

    ~Pair_140856570() { sub_00000001401AE0F0(this); }
};

struct Ref_140856570
{
    void* p;

    ~Ref_140856570() { sub_000000014088AD40(&p); }
};

// Owns an object.
struct Holder_140856570
{
    Object_00000001409A2FA0* p;

    ~Holder_140856570()
    {
        if (p)
            Delete(p);
    }
    static void Delete(Object_00000001409A2FA0* pObject)
    {
        sub_0000000140855A40(pObject);
        GetAllocator()->Free(pObject);
    }
};

struct Owner_140856570
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x20 - 0x08];
    Pair_140856570 aPairs[3];               // 0x20
    char unk0x50[0xB0 - 0x50];
    Ref_140856570 apRefs[3];                // 0xB0
    Holder_140856570 tObject;               // 0xC8

    ~Owner_140856570();
};

// Destructor: deletes the object at 0xC8, then destroys the reference and pair arrays.
// 0x0000000140856570
Owner_140856570::~Owner_140856570()
{
    pVtbl = g_0000000141759B90;
}
