struct Unk1409EAD70Size
{
    unsigned __int64 nSize;                 // 0x00
    int nAlignment;                         // 0x08
};

struct Unk140A5DAB0Arg
{
    char unk0x00[0x0C];
    unsigned int nSize;                     // 0x0C
};

struct Unk1409EAD70
{
    Unk1409EAD70Size GetSize(const Unk140A5DAB0Arg& tArg);
};

// 0x00000001409EAD70
Unk1409EAD70Size Unk1409EAD70::GetSize(const Unk140A5DAB0Arg& tArg)
{
    Unk1409EAD70Size tSize;
    tSize.nSize = (tArg.nSize + 0xFFFF) & 0xFFFF0000;
    tSize.nAlignment = 0x10000;
    return tSize;
}
