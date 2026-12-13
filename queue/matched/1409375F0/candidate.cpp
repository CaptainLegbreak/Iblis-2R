struct Block_14093C0B0
{
    char _unk0x00[0x18];
};

typedef __declspec(align(16)) Block_14093C0B0 AlignedBlock_1409375F0;
extern AlignedBlock_1409375F0 g_0000000141F96560;   // 0x0000000141F96560
// iblis: differs the global is 16-byte aligned, so its copy loads with movaps

struct Base_1409375F0
{
    void sub_00000001409CBB60();   // 0x00000001409CBB60
};

struct Child_1409375F0
{
    void sub_00000001409336B0();   // 0x00000001409336B0
};

struct Object_1409375F0
{
    char pad000[0x8];
    Base_1409375F0 tBase;   // +0x008
    char pad009[0x40F];
    int nCount;   // +0x418
    char pad41C[0x4];
    Child_1409375F0 tChild;   // +0x420
    char pad421[0x93];
    int nState;   // +0x4B4
    Block_14093C0B0 tRange;   // +0x4B8
    char pad4D0[0x4];
    bool bDirty;   // +0x4D4
    char pad4D5[0x3];
    short n4D8;   // +0x4D8
    char pad4DA[0x2];
    int n4DC;   // +0x4DC
    int n4E0;   // +0x4E0

    void Reset();
};

// Same reset as 0x140938D00 for a larger object, which also clears three more fields after its child.
// 0x00000001409375F0
void Object_1409375F0::Reset()
{
    tBase.sub_00000001409CBB60();
    bDirty = true;
    nState = 0;
    tRange = g_0000000141F96560;
    nCount = 0;
    tChild.sub_00000001409336B0();
    n4DC = 0;
    n4E0 = 0;
    n4D8 = 0;
}
