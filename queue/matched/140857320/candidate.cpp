void sub_000000014084CCB0(void* pObject);   // 0x000000014084CCB0
void sub_000000014088B0F0(char* pObject);   // 0x000000014088B0F0
struct SharedPtr_140167830;
void sub_00000001401AE0F0(SharedPtr_140167830* pShared);   // 0x00000001401AE0F0
extern void* g_000000014175A1D0[];   // 0x000000014175A1D0

struct Object_140A14C80
{
    char unk0x00[0xC0];
    ~Object_140A14C80();   // 0x0000000140A14C80
    // iblis: differs declared in-class as the member destructor, which is the tree name Object_140A14C80::~Object_140A14C80
};

struct Pair_140857320
{
    char unk0x00[0x10];
    ~Pair_140857320() { sub_00000001401AE0F0((SharedPtr_140167830*)this); }
};

struct Slot_140857320
{
    void* p;
    ~Slot_140857320() { sub_000000014088B0F0((char*)this); }
};

struct Object_140857320
{
    void** pVtbl;                           // 0x000
    Object_140A14C80 tBase;                   // 0x008
    Pair_140857320 aPairs[8];               // 0x0C8
    Slot_140857320 aSlots[8];               // 0x148
    char unk0x188[0x1E0 - 0x188];
    void* pOwned;                           // 0x1E0

    ~Object_140857320()
    {
        pVtbl = g_000000014175A1D0;
        if (pOwned)
            sub_000000014084CCB0(pOwned);
    }
};

// Destructor.
// 0x0000000140857320
void sub_0000000140857320(Object_140857320* pThis)
{
    pThis->~Object_140857320();
}
