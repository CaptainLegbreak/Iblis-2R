#include "D2Assert.h"

struct D2GameStrc;
struct D2UnitStrc;
struct D2ActiveRoomStrc;

struct D2SaveFileTagStrc
{
    unsigned int dwHeaderMagic;             // 0x00
    unsigned int dwVersion;                 // 0x04
};

struct D2SaveHeaderStrc;

struct SaveData_1402CDDA0
{
    D2SaveHeaderStrc* pSave;                // 0x00
    unsigned int nSize;                     // 0x08
};

struct D2ClientStrc
{
    char unk0x000[0x2A8];
    D2UnitStrc* pPlayer;                    // 0x2A8
    SaveData_1402CDDA0* pSaves;             // 0x2B0
    unsigned long long nSaves;              // 0x2B8
};

struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};

extern const char g_000000014162B770[];   // 0x000000014162B770
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
int sub_00000001402CD1D0(D2GameStrc* pGame, D2ClientStrc* pClient, D2SaveHeaderStrc* pSave, unsigned int nSize, D2UnitStrc** ppPlayer);   // 0x00000001402CD1D0
int sub_000000014035CB00(D2GameStrc* pGame, D2ClientStrc* pClient, D2SaveHeaderStrc* pSave, unsigned int nSize, D2UnitStrc** ppPlayer, D2ActiveRoomStrc* pRoom, int nX, int nY, unsigned int dwVersion);   // 0x000000014035CB00
void sub_00000001402CDBC0_LogSaveError(int nError);   // 0x00000001402CDBC0
void sub_000000014032A3A0(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014032A3A0
void sub_00000001402EA280(D2ClientStrc* pClient);   // 0x00000001402EA280
void sub_000000014031C8F0(D2GameStrc* pGame, D2UnitStrc* pPlayer, int bGameEnter);   // 0x000000014031C8F0

inline int ReadSaveData(D2GameStrc* pGame, D2ClientStrc* pClient, D2SaveHeaderStrc* pSave, unsigned int nSize, D2UnitStrc** ppPlayer, D2CoordStrc tCoord)
{
    if (nSize < 8)
    {
        sub_0000000140B57020("SaveError", 4, g_000000014162B770, 0, "SYSERROR_BADHEADER");
        return 9;
    }
    const D2SaveFileTagStrc tTag = *(D2SaveFileTagStrc*)pSave;
    if (tTag.dwHeaderMagic != 0xAA55AA55)
    {
        sub_0000000140B57020("SaveError", 4, g_000000014162B770, 0, "SYSERROR_BADHEADER");
        return 9;
    }
    int nError;
    if (tTag.dwVersion <= 0x5B)
        nError = sub_00000001402CD1D0(pGame, pClient, pSave, nSize, ppPlayer);
    else
        nError = sub_000000014035CB00(pGame, pClient, pSave, nSize, ppPlayer, nullptr, tCoord.nX, tCoord.nY, tTag.dwVersion);
    sub_00000001402CDBC0_LogSaveError(nError);
    return nError;
}

// PLRSAVE_ReadSaveData (Iblis-Codex)
// 0x00000001402CDDA0
int sub_00000001402CDDA0(D2GameStrc* pGame, D2ClientStrc* pClient, D2UnitStrc** ppPlayer, D2CoordStrc tCoord)
{
    D2_ASSERT(ppPlayer);
    *ppPlayer = nullptr;
    D2_ASSERT(pClient);
    if (!(pClient->nSaves > 0))
        return 14;
    D2SaveHeaderStrc* pSave = pClient->pSaves[0].pSave;
    unsigned int nSize = pClient->pSaves[0].nSize;
    if (!nSize)
        return 14;
    int nError = ReadSaveData(pGame, pClient, pSave, nSize, ppPlayer, tCoord);
    if (nError)
    {
        if (*ppPlayer)
        {
            sub_000000014032A3A0(pGame, *ppPlayer);
            *ppPlayer = nullptr;
        }
        pClient->pPlayer = nullptr;
        return nError;
    }
    if (*ppPlayer)
    {
        sub_00000001402EA280(pClient);
        sub_000000014031C8F0(pGame, *ppPlayer, 0);
    }
    return 0;
}
