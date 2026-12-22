struct Block_14093C0B0
{
    char _unk0x00[0x18];
};

typedef __declspec(align(16)) Block_14093C0B0 AlignedBlock_1409392E0;
extern AlignedBlock_1409392E0 g_0000000141F96560;   // 0x0000000141F96560
// iblis: differs the global is 16-byte aligned, so its copy loads with movaps

struct Base_1409392E0
{
    void sub_00000001409CBB60();   // 0x00000001409CBB60
};

struct Child_1409392E0
{
    void sub_00000001409336B0();   // 0x00000001409336B0
};

struct Object_1409392E0
{
    char pad000[0x8];
    Base_1409392E0 tBase;   // +0x008
    char pad009[0x52F];
    int nCount;   // +0x538
    char pad53C[0x4];
    Child_1409392E0 tChild;   // +0x540
    char pad541[0x9B];
    int nState;   // +0x5DC
    Block_14093C0B0 tRange;   // +0x5E0
    char pad5F8[0x4];
    bool bDirty;   // +0x5FC

    void Reset();
};

// 0x00000001409392E0
void Object_1409392E0::Reset()
{
    tBase.sub_00000001409CBB60();
    bDirty = true;
    nState = 0;
    tRange = g_0000000141F96560;
    nCount = 0;
    tChild.sub_00000001409336B0();
}
