struct Unk140A5DAB0Size
{
    unsigned __int64 nSize;                 // 0x00
    int nAlignment;                         // 0x08
};

struct Unk140A5DAB0Arg
{
    char unk0x00[0x0C];
    unsigned int nSize;                     // 0x0C
};

struct Unk140A5DAB0
{
    Unk140A5DAB0Size GetSize(const Unk140A5DAB0Arg& tArg);
};

// 0x0000000140A5DAB0
Unk140A5DAB0Size Unk140A5DAB0::GetSize(const Unk140A5DAB0Arg& tArg)
{
    Unk140A5DAB0Size tSize;
    tSize.nSize = (tArg.nSize + 0xFFFF) & 0xFFFF0000;
    tSize.nAlignment = 0x10000;
    return tSize;
}
