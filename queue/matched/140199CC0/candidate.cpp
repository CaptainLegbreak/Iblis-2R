unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0

struct Action_140199CC0
{
    char pad0x00[0x10];
    int nButton;                            // 0x10
    char pad0x14[5];
    bool bPressed;                          // 0x19
};
struct Message_1401B3F70
{
    unsigned long long target;              // 0x00
    unsigned long long action;              // 0x08
    void* data;                             // 0x10
    bool flag;                              // 0x18
};
struct Panel_1401B3F70;
struct Focus_1401B3F70
{
    char pad0x00[0x190];
    Panel_1401B3F70* pFocused;              // 0x190
};
struct UI
{
    void** table;
    char pad[0xB0];
    bool pending;                             // 0xB8
    char pad0xB9[0x17];
    Focus_1401B3F70* group;                // 0xD0
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
void sub_00000001401B09F0(Panel_1401B3F70* pPanel, Message_1401B3F70* pMessage);   // 0x00000001401B09F0

struct Object_14019AE10;
bool sub_000000014019C680(Object_14019AE10* pObject);   // 0x000000014019C680
struct Unit;
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is the old build's
inline Unit* GetUnit(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
struct Unit_140236970;
struct ItemData_140199CC0
{
    unsigned int nMagic;                    // 0x00
    char pad04[0x3C];
    void* p40;                              // 0x40
};
ItemData_140199CC0* sub_0000000140236970(Unit* pUnit);   // 0x0000000140236970
// iblis: differs returns the item's record, which this caller checks
struct Position_140199CC0
{
    unsigned short nX;                      // 0x00
    unsigned short nY;                      // 0x02
};
int sub_0000000140240DF0(Unit* pUnit, int* pIds, Position_140199CC0* pPositions, unsigned char* pPages, int* pCount);   // 0x0000000140240DF0
#pragma pack(push, 1)
struct PacketItem_140199CC0
{
    int nId;                                // 0x00
    unsigned char nPosition;                // 0x04
    unsigned char nPage;                    // 0x05
};
// Client packet 0x5D: up to sixteen items to move, with the place each goes to.
struct Packet_140199CC0
{
    unsigned char nPacketId;                // 0x00
    unsigned char nItems;                   // 0x01
    PacketItem_140199CC0 aItems[16];        // 0x02
};
#pragma pack(pop)
void sub_0000000140120D50(void* pPacket, int nSize);   // 0x0000000140120D50
inline void SendItems_140199CC0(const int* pIds, const Position_140199CC0* pPositions, const unsigned char* pPages, unsigned char nItems)
{
    Packet_140199CC0 tPacket;
    tPacket.nPacketId = 0x5D;
    tPacket.nItems = nItems;
    for (unsigned long long i = 0; i < nItems; ++i)
    {
        tPacket.aItems[i].nId = pIds[i];
        tPacket.aItems[i].nPosition = (unsigned char)((pPositions[i].nY << 4) + pPositions[i].nX);
        tPacket.aItems[i].nPage = pPages[i];
    }
    sub_0000000140120D50(&tPacket, sizeof(tPacket));
}
void SOUNDINST_PlaySound(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x00000001400F0180
char* sub_00000001400BD800();   // 0x00000001400BD800
// iblis: differs the registry object, as bytes
void sub_00000001400C0520(void* pFirst, void* pUnused, void* pSecond);   // 0x00000001400C0520
// iblis: differs this unit uses the type it needs of it

struct Inventory_140199CC0
{
    char pad000[0x5C4];
    int nUnitId;                            // 0x5C4
    int nUnitType;                          // 0x5C8
};

// Controller button 4 on a focused inventory panel: finds where the pointed-at item's contents can go and asks the
// server to move them, with a sound. Other messages go to the base panel.
// 0x0000000140199CC0
void sub_0000000140199CC0(Inventory_140199CC0* pThis, Message_1401B3F70* pMessage)
{
    if (g_0000000141DCF25F && pMessage->target == sub_000000014005FAB0("nputMessage", 0xaf64044c86023084ull))
    {
        UI* pUI = g_0000000141E076A8;
        if (!pUI || !pUI->pending)
        {
            Action_140199CC0* pAction = (Action_140199CC0*)pMessage->data;
            if (pUI->group->pFocused == (Panel_1401B3F70*)pThis
                && pMessage->action == sub_000000014005FAB0("ontrollerActionBegin", 0xaf63fe4c86022652ull)
                && pAction->nButton == 4 && pAction->bPressed
                && sub_000000014019C680((Object_14019AE10*)pThis))
            {
                Unit* pUnit = nullptr;
                if (pThis->nUnitId != -1 || pThis->nUnitType != 6)
                    pUnit = GetUnit(pThis->nUnitId, pThis->nUnitType);
                ItemData_140199CC0* pData = sub_0000000140236970(pUnit);
                if (!pData || pData->nMagic != 0x1020304 || !pData->p40)
                {
                    int aIds[16];
                    Position_140199CC0 aPositions[16];
                    unsigned char aPages[16];
                    int nCount = 0;
                    if (sub_0000000140240DF0(pUnit, aIds, aPositions, aPages, &nCount) && nCount > 0)
                    {
                        SendItems_140199CC0(aIds, aPositions, aPages, (unsigned char)nCount);
                        SOUNDINST_PlaySound(0xEB, nullptr, nullptr, nullptr, false);
                        char* pState = sub_00000001400BD800();
                        if (g_0000000141DCF25F)
                            sub_00000001400C0520(pState + 0x13F4, nullptr, pState + 0xDF40);
                    }
                }
                if (g_0000000141E076A8)
                    g_0000000141E076A8->pending = true;
                return;
            }
        }
    }
    sub_00000001401B09F0((Panel_1401B3F70*)pThis, pMessage);
}
