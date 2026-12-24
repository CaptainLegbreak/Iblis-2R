struct Block_1408CA840
{
    char _unk0x00[0x18];
};

typedef __declspec(align(16)) Block_1408CA840 AlignedBlock_1408CA220;
extern AlignedBlock_1408CA220 g_0000000141EA7150;   // 0x0000000141EA7150
// iblis: differs the global is 16-byte aligned, so its copy loads with movaps

struct Base_1408CA220
{
    void sub_0000000140958F50();   // 0x0000000140958F50
};

struct Child_1408CA220
{
    void Clear();   // 0x00000001408C1E40
};

struct Object_1408CA220
{
    char pad000[0x8];
    Base_1408CA220 tBase;   // +0x008
    char pad009[0x26F];
    int nCount;   // +0x278
    char pad27C[0x4];
    Child_1408CA220 tChild;   // +0x280
    char pad281[0x8B];
    int nState;   // +0x30C
    Block_1408CA840 tRange;   // +0x310
    char pad328[0x4];
    bool bDirty;   // +0x32C

    void Reset();
};

// 0x00000001408CA220
void Object_1408CA220::Reset()
{
    tBase.sub_0000000140958F50();
    bDirty = true;
    nState = 0;
    tRange = g_0000000141EA7150;
    nCount = 0;
    tChild.Clear();
}
