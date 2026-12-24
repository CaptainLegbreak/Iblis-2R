struct Block_1408CA840
{
    char _unk0x00[0x18];
};

typedef __declspec(align(16)) Block_1408CA840 AlignedBlock_1408C9C40;
extern AlignedBlock_1408C9C40 g_0000000141EA7150;   // 0x0000000141EA7150
// iblis: differs the global is 16-byte aligned, so its copy loads with movaps

struct Base_1408C9C40
{
    void sub_0000000140958F50();   // 0x0000000140958F50
};

struct Child_1408C9C40
{
    void Clear();   // 0x00000001408C1E40
};

struct Object_1408C9C40
{
    char pad000[0x8];
    Base_1408C9C40 tBase;   // +0x008
    char pad009[0x40F];
    int nCount;   // +0x418
    char pad41C[0x4];
    Child_1408C9C40 tChild;   // +0x420
    char pad421[0x8B];
    int nState;   // +0x4AC
    Block_1408CA840 tRange;   // +0x4B0
    char pad4C8[0x4];
    bool bDirty;   // +0x4CC

    void Reset();
};

// 0x00000001408C9C40
void Object_1408C9C40::Reset()
{
    tBase.sub_0000000140958F50();
    bDirty = true;
    nState = 0;
    tRange = g_0000000141EA7150;
    nCount = 0;
    tChild.Clear();
}
