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
void sub_00000001407E4890(Object_0000000140930360* pObject);   // 0x00000001407E4890
void sub_0000000140819940(void** ppObj);   // 0x0000000140819940
void sub_00000001401707A0(void* pObject);   // 0x00000001401707A0
// iblis: differs this unit's own types for the same values
extern const char g_000000014166CA08[];   // 0x000000014166CA08

struct Pair_1407E53C0
{
    void* p00;
    void* p08;

    ~Pair_1407E53C0() { sub_00000001401707A0(this); }
};

struct Ref_1407E53C0
{
    void* p;

    ~Ref_1407E53C0() { sub_0000000140819940(&p); }
};

// Owns an object.
struct Holder_1407E53C0
{
    Object_0000000140930360* p;

    ~Holder_1407E53C0()
    {
        if (p)
            Delete(p);
    }
    static void Delete(Object_0000000140930360* pObject)
    {
        sub_00000001407E4890(pObject);
        GetAllocator()->Free(pObject);
    }
};

struct Owner_1407E53C0
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x20 - 0x08];
    Pair_1407E53C0 aPairs[3];               // 0x20
    char unk0x50[0xB0 - 0x50];
    Ref_1407E53C0 apRefs[3];                // 0xB0
    Holder_1407E53C0 tObject;               // 0xC8

    ~Owner_1407E53C0();
};

// Destructor: deletes the object at 0xC8, then destroys the reference and pair arrays.
// 0x00000001407E53C0
Owner_1407E53C0::~Owner_1407E53C0()
{
    pVtbl = g_000000014166CA08;
}
