struct Block_1408CA840
{
    char _unk0x00[0x18];
};

typedef __declspec(align(16)) Block_1408CA840 AlignedBlock_1408C84A0;
extern AlignedBlock_1408C84A0 g_0000000141EA7150;   // 0x0000000141EA7150
// iblis: differs the global is 16-byte aligned, so its copy loads with movaps

struct Base_1408C84A0
{
    void sub_0000000140958F50();   // 0x0000000140958F50
};

struct Child_1408C84A0
{
    void Clear();   // 0x00000001408C1E40
};

struct Object_1408C84A0
{
    char pad000[0x8];
    Base_1408C84A0 tBase;   // +0x008
    char pad009[0x517];
    int nCount;   // +0x520
    char pad524[0x4];
    Child_1408C84A0 tChild;   // +0x528
    char pad529[0x8B];
    int nState;   // +0x5B4
    Block_1408CA840 tRange;   // +0x5B8
    char pad5D0[0x4];
    bool bDirty;   // +0x5D4

    void Reset();
};

// 0x00000001408C84A0
void Object_1408C84A0::Reset()
{
    tBase.sub_0000000140958F50();
    bDirty = true;
    nState = 0;
    tRange = g_0000000141EA7150;
    nCount = 0;
    tChild.Clear();
}
