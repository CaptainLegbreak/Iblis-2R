#pragma pack(push, 2)
struct sub_000000014011DFF0_Entry
{
    int nFirst;                                      // +0x00
    unsigned short nState;                           // +0x04
    int nSecond;                                     // +0x06
};
#pragma pack(pop)

extern sub_000000014011DFF0_Entry g_00000001422A8630[138];   // 0x00000001422A8630

// 0x000000014011DFF0
bool sub_000000014011DFF0(int nFirst, int nSecond)
{
    for (int i = 0; i < 138; ++i)
    {
        sub_000000014011DFF0_Entry* pEntry = &g_00000001422A8630[i];
        if (nFirst == pEntry->nFirst && nSecond == pEntry->nSecond)
        {
            bool bChanged = pEntry->nState != 0xFFFF;
            pEntry->nState = 0xFFFF;
            return bChanged;
        }
    }

    return false;
}
