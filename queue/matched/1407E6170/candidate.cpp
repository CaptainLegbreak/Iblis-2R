void sub_00000001407DBB70(void* pObject);   // 0x00000001407DBB70
void sub_0000000140819CF0(char* pObject);   // 0x0000000140819CF0
struct SharedPtr_140139350;
void sub_00000001401707A0(SharedPtr_140139350* pShared);   // 0x00000001401707A0
extern void* g_000000014166D028[];   // 0x000000014166D028

struct Object_1409A2070
{
    char unk0x00[0xC0];
    ~Object_1409A2070();   // 0x00000001409A2070
    // iblis: differs declared in-class as the member destructor, which is the tree name Object_1409A2070::~Object_1409A2070
};

struct Pair_1407E6170
{
    char unk0x00[0x10];
    ~Pair_1407E6170() { sub_00000001401707A0((SharedPtr_140139350*)this); }
};

struct Slot_1407E6170
{
    void* p;
    ~Slot_1407E6170() { sub_0000000140819CF0((char*)this); }
};

struct Object_1407E6170
{
    void** pVtbl;                           // 0x000
    Object_1409A2070 tBase;                   // 0x008
    Pair_1407E6170 aPairs[8];               // 0x0C8
    Slot_1407E6170 aSlots[8];               // 0x148
    char unk0x188[0x1E0 - 0x188];
    void* pOwned;                           // 0x1E0

    ~Object_1407E6170()
    {
        pVtbl = g_000000014166D028;
        if (pOwned)
            sub_00000001407DBB70(pOwned);
    }
};

// Destructor.
// 0x00000001407E6170
void sub_00000001407E6170(Object_1407E6170* pThis)
{
    pThis->~Object_1407E6170();
}
