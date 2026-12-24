// Sends a mode request with a position for the object on behalf of the local player, applies it locally, and in mode 2
// also calls 0x14015E490.
struct Unit;

struct Point_14013EE60
{
    int nX;               // 0x00
    int nY;               // 0x04
};

struct __declspec(align(16)) Request_14013EE60
{
    int nType;            // 0x00
    int nFlags;           // 0x04
    short nId;            // 0x08
    short nPad;           // 0x0A
    int nValue;           // 0x0C

    Request_14013EE60()
    {
    }

    Request_14013EE60(int nType_, int nFlags_, short nId_, short nPad_, int nValue_)
        : nType(nType_), nFlags(nFlags_), nId(nId_), nPad(nPad_), nValue(nValue_)
    {
    }
};

Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
void* GetPlayerData(Unit* pUnit);   // 0x0000000140236970
void sub_000000014015D510(Unit* pPlayer, void* pPlayerData, void* pObject, Request_14013EE60* pRequest);   // 0x000000014015D510
void sub_000000014013F170(void* pObject, void* pPlayerData, int nValue);   // 0x000000014013F170
void sub_000000014015E490();   // 0x000000014015E490
extern int g_PlayerIndex;   // 0x0000000141DD2314

// 0x000000014013EE60
void sub_000000014013EE60(void* pObject, unsigned char nMode, const Point_14013EE60* pPoint)
{
    Unit* pPlayer = sub_000000014006B290(g_PlayerIndex);
    if (!pPlayer || !pObject)
        return;
    void* pPlayerData = GetPlayerData(pPlayer);
    Request_14013EE60 tRequest;
    tRequest = Request_14013EE60(0, nMode, (short)pPoint->nX, (short)pPoint->nY, 0);
    sub_000000014015D510(pPlayer, pPlayerData, pObject, &tRequest);
    sub_000000014013F170(pObject, pPlayerData, 0);
    if (nMode == 2)
        sub_000000014015E490();
}
