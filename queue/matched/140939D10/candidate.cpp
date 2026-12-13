struct Block_14093C0B0
{
    char _unk0x00[0x18];
};

typedef __declspec(align(16)) Block_14093C0B0 AlignedBlock_140939D10;
extern AlignedBlock_140939D10 g_0000000141F96560;   // 0x0000000141F96560
// iblis: differs the global is 16-byte aligned, so its copy loads with movaps

struct Base_140939D10
{
    void sub_00000001409CBB60();   // 0x00000001409CBB60
};

struct Child_140939D10
{
    void sub_00000001409336B0();   // 0x00000001409336B0
};

struct Object_140939D10
{
    char pad000[0x8];
    Base_140939D10 tBase;   // +0x008
    char pad009[0x517];
    int nCount;   // +0x520
    char pad524[0x4];
    Child_140939D10 tChild;   // +0x528
    char pad529[0x8B];
    int nState;   // +0x5B4
    Block_14093C0B0 tRange;   // +0x5B8
    char pad5D0[0x4];
    bool bDirty;   // +0x5D4

    void Reset();
};

// 0x0000000140939D10
void Object_140939D10::Reset()
{
    tBase.sub_00000001409CBB60();
    bDirty = true;
    nState = 0;
    tRange = g_0000000141F96560;
    nCount = 0;
    tChild.sub_00000001409336B0();
}
