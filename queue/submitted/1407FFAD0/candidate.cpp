struct D2Name1407FFAD0Strc
{
    const char* szName;                 // 0x00
    int nLength;                        // 0x08
};

struct D2Object1407FFAD0Strc
{
    D2Name1407FFAD0Strc GetName();
};

// 0x00000001407FFAD0
D2Name1407FFAD0Strc D2Object1407FFAD0Strc::GetName()
{
    D2Name1407FFAD0Strc tName;
    tName.szName = "PopcornFX";
    tName.nLength = 9;
    return tName;
}
