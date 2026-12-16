struct Config_140C36E90
{
    char unk0x000000[0x508238];
    const char* szHost;                     // 0x508238
};

inline int CompareN_140C36E90(const char* s1, const char* s2, unsigned long long n)
{
    while (n)
    {
        int c1 = (unsigned char)*s1++;
        --n;
        int c2 = (unsigned char)*s2++;
        if (!c1 || c1 != c2)
            return c1 - c2;
    }
    return 0;
}

inline const char* FindDomain_140C36E90(const char* szHost, const char* szDomain, unsigned long long nLength)
{
    for (; *szHost; ++szHost)
    {
        if (CompareN_140C36E90(szHost, szDomain, nLength) == 0)
            return szHost;
    }
    return 0;
}

// Picks the login server: the development one when the configured host contains ".bgs.battle.net".
// 0x0000000140C36E90
const char* sub_0000000140C36E90(Config_140C36E90* pConfig)
{
    const char* szFound = FindDomain_140C36E90(pConfig->szHost, ".bgs.battle.net", 15);
    return !szFound ? "https://login.battle.net" : "https://login-dev.battle.net";
}
