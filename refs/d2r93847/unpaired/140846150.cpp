// Returns the size pair from 0x14014F1F0 (first) and 0x14014F200 (second) by value.

struct sub_0000000140846150_Size
{
    int nWidth;                                      // +0x00
    int nHeight;                                     // +0x04
};

int sub_000000014014F1F0();   // 0x000000014014F1F0
int sub_000000014014F200();   // 0x000000014014F200

// 0x0000000140846150
sub_0000000140846150_Size sub_0000000140846150()
{
    sub_0000000140846150_Size tSize;
    tSize.nWidth = sub_000000014014F1F0();
    tSize.nHeight = sub_000000014014F200();
    return tSize;
}
