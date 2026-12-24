struct D2Name1407FFAD0Strc
{
    const char* szName;                 // 0x00
    int nLength;                        // 0x08
};

struct D2Object14078E9B0Strc
{
    D2Name1407FFAD0Strc GetName();
};

// 0x000000014078E9B0
D2Name1407FFAD0Strc D2Object14078E9B0Strc::GetName()
{
    D2Name1407FFAD0Strc tName;
    tName.szName = "PopcornFX";
    tName.nLength = 9;
    return tName;
}
