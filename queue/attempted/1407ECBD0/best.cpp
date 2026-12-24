// Destroys a large state object: its arrays and parts in reverse order, last the 32 slots at its front.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Array_1407ECBD0
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10: negative when the storage is not owned

    __forceinline ~Array_1407ECBD0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Owner_1407EE520;
void sub_00000001407EE520(Owner_1407EE520* pOwner);   // 0x00000001407EE520
void sub_00000001407EEA40(Owner_1407EE520* pOwner);   // 0x00000001407EEA40
struct Element_140843D40
{
    char a[0x20];
};
void sub_0000000140843D40(Element_140843D40* pFirst, Element_140843D40* pLast);   // 0x0000000140843D40
struct Object_1407EE570
{
    char a[0xD8];

    ~Object_1407EE570();   // 0x00000001407EE570
};
struct Slot_1407ECBD0
{
    char a[0x188];

    __forceinline ~Slot_1407ECBD0() { sub_00000001407EE520((Owner_1407EE520*)this); }
};
struct Part_1407ECBD0
{
    char a[0x168];

    __forceinline ~Part_1407ECBD0() { sub_00000001407EEA40((Owner_1407EE520*)this); }
};
struct Elements_1407ECBD0
{
    Element_140843D40* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10

    __forceinline ~Elements_1407ECBD0()
    {
        sub_0000000140843D40(pData, pData + nCount);
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};
struct Object_1407ECBD0
{
    Slot_1407ECBD0 aSlots[32];              // 0x0000
    char unk0x3100[0x8];
    Array_1407ECBD0 t3108;                  // 0x3108
    char unk0x3120[0x210];
    Array_1407ECBD0 t3330;                  // 0x3330
    char unk0x3348[0x100];
    Object_1407EE570 t3448;                 // 0x3448
    Part_1407ECBD0 t3520;                   // 0x3520
    Array_1407ECBD0 t3688;                  // 0x3688
    char unk0x36A0[0x8];
    Part_1407ECBD0 t36A8;                   // 0x36A8
    Array_1407ECBD0 t3810;                  // 0x3810
    char unk0x3828[0x10];
    Elements_1407ECBD0 t3838;               // 0x3838
    char unk0x3850[0x8];
    Array_1407ECBD0 t3858;                  // 0x3858
    char unk0x3870[0x8];
    Array_1407ECBD0 t3878;                  // 0x3878

    ~Object_1407ECBD0();
};

// 0x00000001407ECBD0
Object_1407ECBD0::~Object_1407ECBD0()
{
}
