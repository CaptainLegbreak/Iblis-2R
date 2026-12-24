struct Block_1408CA840
{
    char _unk0x00[0x18];
};

typedef __declspec(align(16)) Block_1408CA840 AlignedBlock_1408C8BF0;
extern AlignedBlock_1408C8BF0 g_0000000141EA7150;   // 0x0000000141EA7150
// iblis: differs the global is 16-byte aligned, so its copy loads with movaps

struct Base_1408C8BF0
{
    void sub_0000000140958F50();   // 0x0000000140958F50
};

struct Child_1408C8BF0
{
    void Clear();   // 0x00000001408C1E40
};

struct Object_1408C8BF0
{
    char pad000[0x8];
    Base_1408C8BF0 tBase;   // +0x008
    char pad009[0x52F];
    int nCount;   // +0x538
    char pad53C[0x4];
    Child_1408C8BF0 tChild;   // +0x540
    char pad541[0x8B];
    int nState;   // +0x5CC
    Block_1408CA840 tRange;   // +0x5D0
    char pad5E8[0x4];
    bool bDirty;   // +0x5EC

    void Reset();
};

// 0x00000001408C8BF0
void Object_1408C8BF0::Reset()
{
    tBase.sub_0000000140958F50();
    bDirty = true;
    nState = 0;
    tRange = g_0000000141EA7150;
    nCount = 0;
    tChild.Clear();
}
