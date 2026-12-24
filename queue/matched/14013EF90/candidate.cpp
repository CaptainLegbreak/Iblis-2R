// Sends a request for the object on behalf of the local player, then applies it locally.
struct Unit;

struct Request_14013EF90
{
    int nType;            // 0x00
    int nFlags;           // 0x04
    short nId;            // 0x08
    short nPad;           // 0x0A
    int nValue;           // 0x0C

    Request_14013EF90()
    {
    }
};

Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
void* GetPlayerData(Unit* pUnit);   // 0x0000000140236970
void sub_000000014015D510(Unit* pPlayer, void* pPlayerData, void* pObject, Request_14013EF90* pRequest);   // 0x000000014015D510
struct Inventory;
void sub_000000014013F170(Unit* pUnit,Inventory* pInventory,int nMode);   // 0x000000014013F170
extern int g_PlayerIndex;   // 0x0000000141DD2314

// 0x000000014013EF90
void sub_000000014013EF90(void* pObject, int nId)
{
    Unit* pPlayer = sub_000000014006B290(g_PlayerIndex);
    if (!pPlayer || !pObject)
        return;
    void* pPlayerData = GetPlayerData(pPlayer);
    Request_14013EF90 tRequest;
    tRequest.nType = 1;
    tRequest.nFlags = 0xFF;
    tRequest.nId = (short)nId;
    tRequest.nPad = 0;
    tRequest.nValue = nId;
    sub_000000014015D510(pPlayer, pPlayerData, pObject, &tRequest);
    sub_000000014013F170((Unit*)pObject, (Inventory*)pPlayerData, 1);
}
