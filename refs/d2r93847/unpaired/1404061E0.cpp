struct D2GameStrc;

extern D2GameStrc* g_0000000142A9C020[0x400];   // 0x0000000142A9C020

// 0x00000001404061E0
D2GameStrc* sub_00000001404061E0(unsigned short nGameId)
{
    if ((unsigned short)(nGameId - 1) <= 0x3FF)
    {
        D2GameStrc* pGame = g_0000000142A9C020[nGameId - 1];
        if ((unsigned long long)pGame + 1 > 1)
        {
            return pGame;
        }
    }

    return nullptr;
}
