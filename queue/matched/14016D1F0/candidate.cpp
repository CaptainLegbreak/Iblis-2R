// Sends a request for the object on behalf of the local player, then applies it locally.
struct Unit;

struct Request_14016D1F0
{
    int nType;            // 0x00
    int nFlags;           // 0x04
    short nId;            // 0x08
    short nPad;           // 0x0A
    int nValue;           // 0x0C

    Request_14016D1F0()
    {
    }
};

Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
void* GetPlayerData(Unit* pUnit);   // 0x000000014027D6D0
void sub_0000000140194340(Unit* pPlayer, void* pPlayerData, void* pObject, Request_14016D1F0* pRequest);   // 0x0000000140194340
struct Inventory;
void sub_000000014016D3D0(Unit* pUnit,Inventory* pInventory,int nMode);   // 0x000000014016D3D0
extern int g_PlayerIndex;   // 0x0000000141EBE5EC

// 0x000000014016D1F0
void sub_000000014016D1F0(void* pObject, int nId)
{
    Unit* pPlayer = sub_0000000140073B10(g_PlayerIndex);
    if (!pPlayer || !pObject)
        return;
    void* pPlayerData = GetPlayerData(pPlayer);
    Request_14016D1F0 tRequest;
    tRequest.nType = 1;
    tRequest.nFlags = 0xFF;
    tRequest.nId = (short)nId;
    tRequest.nPad = 0;
    tRequest.nValue = nId;
    sub_0000000140194340(pPlayer, pPlayerData, pObject, &tRequest);
    sub_000000014016D3D0((Unit*)pObject, (Inventory*)pPlayerData, 1);
}
