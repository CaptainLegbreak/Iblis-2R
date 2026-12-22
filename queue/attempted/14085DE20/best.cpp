// Destroys a large state object: its arrays and parts in reverse order, last the 32 slots at its front.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Array_14085DE20
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10: negative when the storage is not owned

    __forceinline ~Array_14085DE20()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Owner_14085F770;
void sub_000000014085F770(Owner_14085F770* pOwner);   // 0x000000014085F770
void sub_000000014085FC90(Owner_14085F770* pOwner);   // 0x000000014085FC90
struct Element_1408B5140
{
    char a[0x20];
};
void sub_00000001408B5140(Element_1408B5140* pFirst, Element_1408B5140* pLast);   // 0x00000001408B5140
struct Object_14085F7C0
{
    char a[0xD8];

    ~Object_14085F7C0();   // 0x000000014085F7C0
};
struct Slot_14085DE20
{
    char a[0x188];

    __forceinline ~Slot_14085DE20() { sub_000000014085F770((Owner_14085F770*)this); }
};
struct Part_14085DE20
{
    char a[0x168];

    __forceinline ~Part_14085DE20() { sub_000000014085FC90((Owner_14085F770*)this); }
};
struct Elements_14085DE20
{
    Element_1408B5140* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10

    __forceinline ~Elements_14085DE20()
    {
        sub_00000001408B5140(pData, pData + nCount);
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
};
struct Object_14085DE20
{
    Slot_14085DE20 aSlots[32];              // 0x0000
    char unk0x3100[0x8];
    Array_14085DE20 t3108;                  // 0x3108
    char unk0x3120[0x210];
    Array_14085DE20 t3330;                  // 0x3330
    char unk0x3348[0x100];
    Object_14085F7C0 t3448;                 // 0x3448
    Part_14085DE20 t3520;                   // 0x3520
    Array_14085DE20 t3688;                  // 0x3688
    char unk0x36A0[0x8];
    Part_14085DE20 t36A8;                   // 0x36A8
    Array_14085DE20 t3810;                  // 0x3810
    char unk0x3828[0x10];
    Elements_14085DE20 t3838;               // 0x3838
    char unk0x3850[0x8];
    Array_14085DE20 t3858;                  // 0x3858
    char unk0x3870[0x8];
    Array_14085DE20 t3878;                  // 0x3878

    ~Object_14085DE20();
};

// 0x000000014085DE20
Object_14085DE20::~Object_14085DE20()
{
}
