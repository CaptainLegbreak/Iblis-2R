struct D2GameStrc;
struct D2UnitStrc;
struct D2ClientStrc;
struct D2PlayerDataStrc
{
    char _unk0x00[0xF0];
    D2ClientStrc* pClient;                  // 0xF0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char _unk0x08[0x10 - 0x08];
    D2PlayerDataStrc* pPlayerData;          // 0x10
};
int sub_00000001402CBF40(D2GameStrc* pGame, D2UnitStrc* pPlayer, unsigned int nVersion, const unsigned char* pData, unsigned int nLength, int* pnLengthRead, void** ppUnit);   // 0x00000001402CBF40
D2UnitStrc* sub_0000000140357970(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nArg3, void* pArg4, bool bArg5, bool bArg6, void* pArg7);   // 0x0000000140357970
void SUNITMSG_SendUnitToClient(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ClientStrc* pClient);   // 0x000000014036C9D0
int sub_000000014023E720();   // 0x000000014023E720
__forceinline D2ClientStrc* GetClient(D2UnitStrc* pUnit)
{
    return pUnit && pUnit->dwUnitType == 0 ? pUnit->pPlayerData->pClient : nullptr;
}
inline void MakeStashTab(D2GameStrc* game, D2UnitStrc* pPlayer)
{
    D2UnitStrc* const sharedStashUnit = sub_0000000140357970(game, pPlayer, 0, nullptr, true, false, nullptr);
    if (sharedStashUnit)
        SUNITMSG_SendUnitToClient(game, sharedStashUnit, GetClient(pPlayer));
}

// Loads the shared stash's tabs from a save, or makes empty ones when there is no save. Returns 0, 1 for a version that is
// too old, or 0x1B for a damaged save.
// 0x0000000140358110
int sub_0000000140358110(D2GameStrc* game, D2UnitStrc* pPlayer, unsigned long long nSize, const unsigned char* pSave, int nUnused)
{
    if (nSize > 0)
    {
        const int nLength = (int)nSize;
        const unsigned char* pData = pSave;
        const unsigned char* const pEnd = pData + nLength;
        unsigned int nVersion = 0;
        if ((unsigned long long)nLength >= 4)
        {
            nVersion = *(const unsigned int*)pData;
            pData += 4;
        }
        if (nVersion <= 0x60)
            return 1;
        unsigned short nTabs = 0;
        if ((unsigned long long)(int)(pEnd - pData) < 2)
            return 0x1B;
        nTabs = *(const unsigned short*)pData;
        pData += 2;
        const unsigned int* const pLengths = (const unsigned int*)pData;
        pData += nTabs * sizeof(unsigned int);
        for (int i = 0; i < nTabs; ++i)
        {
            const unsigned int tabBufLength = pLengths[i];
            if (tabBufLength > 0)
            {
                int lengthRead = 0;
                void* pUnit = nullptr;
                if (sub_00000001402CBF40(game, pPlayer, nVersion, pData, tabBufLength, &lengthRead, &pUnit))
                    return 0x1B;
                pData += lengthRead;
            }
            else
                MakeStashTab(game, pPlayer);
        }
    }
    else
    {
        for (unsigned int i = 0; i < (unsigned int)sub_000000014023E720(); ++i)
            MakeStashTab(game, pPlayer);
    }
    return 0;
}
