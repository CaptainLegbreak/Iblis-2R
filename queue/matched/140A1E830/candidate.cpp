struct TableEntry
{
    unsigned long long nId;   // +0x00
    char pad08[0x0C];
    char bFlag;               // +0x14
    char pad15[0x1B];
};

struct Target
{
    char pad00[0x1A];
    unsigned short nId;       // +0x1A
    char pad1C[0x06];
    char nState;              // +0x22
};

extern TableEntry g_0000000141D15F88[0x221];   // 0x0000000141D15F88

// 0x0000000140A1E830
void sub_0000000140A1E830(void* pUnused, Target* pTarget)
{
    pTarget->nState = 3;
    auto fnCheck = [&](unsigned int i)
    {
        if (g_0000000141D15F88[i].nId == pTarget->nId)
        {
            pTarget->nState = g_0000000141D15F88[i].bFlag ? 2 : 3;
        }
    };
    for (unsigned int i = 0; i < 0x221; ++i)
    {
        fnCheck(i);
    }
}
