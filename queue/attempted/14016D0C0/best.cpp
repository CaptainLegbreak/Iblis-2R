// Sends a mode request with a position for the object on behalf of the local player, applies it locally, and in mode 2
// also calls 0x140195280.
struct Unit;

struct Point_14016D0C0
{
    int nX;               // 0x00
    int nY;               // 0x04
};

struct __declspec(align(16)) Request_14016D0C0
{
    int nType;            // 0x00
    int nFlags;           // 0x04
    short nId;            // 0x08
    short nPad;           // 0x0A
    int nValue;           // 0x0C

    Request_14016D0C0()
    {
    }

    Request_14016D0C0(int nType_, int nFlags_, short nId_, short nPad_, int nValue_)
        : nType(nType_), nFlags(nFlags_), nId(nId_), nPad(nPad_), nValue(nValue_)
    {
    }
};

Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
void* GetPlayerData(Unit* pUnit);   // 0x000000014027D6D0
void sub_0000000140194340(Unit* pPlayer, void* pPlayerData, void* pObject, Request_14016D0C0* pRequest);   // 0x0000000140194340
void sub_000000014016D3D0(void* pObject, void* pPlayerData, int nValue);   // 0x000000014016D3D0
void sub_0000000140195280();   // 0x0000000140195280
extern int g_PlayerIndex;   // 0x0000000141EBE5EC

// 0x000000014016D0C0
void sub_000000014016D0C0(void* pObject, unsigned char nMode, const Point_14016D0C0* pPoint)
{
    Unit* pPlayer = sub_0000000140073B10(g_PlayerIndex);
    if (!pPlayer || !pObject)
        return;
    void* pPlayerData = GetPlayerData(pPlayer);
    Request_14016D0C0 tRequest;
    tRequest = Request_14016D0C0(0, nMode, (short)pPoint->nX, (short)pPoint->nY, 0);
    sub_0000000140194340(pPlayer, pPlayerData, pObject, &tRequest);
    sub_000000014016D3D0(pObject, pPlayerData, 0);
    if (nMode == 2)
        sub_0000000140195280();
}
