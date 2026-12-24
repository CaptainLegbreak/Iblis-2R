struct D2Name1407FEB50Strc
{
    const char* szName;                 // 0x00
    int nLength;                        // 0x08
};

struct D2Object14078DA30Strc
{
    D2Name1407FEB50Strc GetName();
};

// 0x000000014078DA30
D2Name1407FEB50Strc D2Object14078DA30Strc::GetName()
{
    D2Name1407FEB50Strc tName;
    tName.szName = "User";
    tName.nLength = 4;
    return tName;
}
