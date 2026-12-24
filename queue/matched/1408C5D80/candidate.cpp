struct Block_1408CA840
{
    char _unk0x00[0x18];
};

typedef __declspec(align(16)) Block_1408CA840 AlignedBlock_1408C5D80;
extern AlignedBlock_1408C5D80 g_0000000141EA7150;   // 0x0000000141EA7150
// iblis: differs the global is 16-byte aligned, so its copy loads with movaps

struct Base_1408C5D80
{
    void sub_0000000140958F50();   // 0x0000000140958F50
};

struct Child_1408C5D80
{
    void Clear();   // 0x00000001408C1E40
};

struct Object_1408C5D80
{
    char pad000[0x8];
    Base_1408C5D80 tBase;   // +0x008
    char pad009[0x40F];
    int nCount;   // +0x418
    char pad41C[0x4];
    Child_1408C5D80 tChild;   // +0x420
    char pad421[0x93];
    int nState;   // +0x4B4
    Block_1408CA840 tRange;   // +0x4B8
    char pad4D0[0x4];
    bool bDirty;   // +0x4D4
    char pad4D5[0x3];
    short n4D8;   // +0x4D8
    char pad4DA[0x2];
    int n4DC;   // +0x4DC
    int n4E0;   // +0x4E0

    void Reset();
};

// Same reset as 0x1408C7490 for a larger object, which also clears three more fields after its child.
// 0x00000001408C5D80
void Object_1408C5D80::Reset()
{
    tBase.sub_0000000140958F50();
    bDirty = true;
    nState = 0;
    tRange = g_0000000141EA7150;
    nCount = 0;
    tChild.Clear();
    n4DC = 0;
    n4E0 = 0;
    n4D8 = 0;
}
