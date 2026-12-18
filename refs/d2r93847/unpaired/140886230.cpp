// Runs 0x140856C70 on the loading state, then stores the size pair 0x140846150 returns at +0x278.

struct sub_0000000140886230_Size
{
    int nWidth;                                      // +0x00
    int nHeight;                                     // +0x04
};

struct D2RLoadingStrc
{
    char _unk0x00[0x168];
    void* p0x168;                                    // +0x168
    char _unk0x170[0x108];
    sub_0000000140886230_Size tSize;                 // +0x278
};

void sub_0000000140856C70(D2RLoadingStrc* p);   // 0x0000000140856C70
sub_0000000140886230_Size sub_0000000140846150();   // 0x0000000140846150

// 0x0000000140886230
void sub_0000000140886230(D2RLoadingStrc* pLoading)
{
    sub_0000000140856C70(pLoading);
    pLoading->tSize = sub_0000000140846150();
}
