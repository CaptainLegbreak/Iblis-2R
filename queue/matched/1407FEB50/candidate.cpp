struct D2Name1407FEB50Strc
{
    const char* szName;                 // 0x00
    int nLength;                        // 0x08
};

struct D2Object1407FEB50Strc
{
    D2Name1407FEB50Strc GetName();
};

// 0x00000001407FEB50
D2Name1407FEB50Strc D2Object1407FEB50Strc::GetName()
{
    D2Name1407FEB50Strc tName;
    tName.szName = "User";
    tName.nLength = 4;
    return tName;
}
