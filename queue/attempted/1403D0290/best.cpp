struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct Game;
struct Room;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
D2ActiveRoomStrc* sub_0000000140255D60(D2ActiveRoomStrc* p,int x,int y);   // 0x0000000140255D60
void* AllocUnit(int,int,int,int,Game*,Room*,unsigned short,int,int,void*);   // 0x000000014032B170

struct Spawned_1403D0290
{
    char pad00[8];
    int nUnitId;                            // 0x08
};

struct Marker_1403D0290
{
    int nType;                              // 0x000
    char pad004[0xBD - 0x04];
    bool bSpawned;                          // 0x0BD
    char pad0BE[0xC0 - 0xBE];
    int nUnitId;                            // 0x0C0
    int nX;                                 // 0x0C4
    int nY;                                 // 0x0C8
    char pad0CC[0x310 - 0xCC];
    Marker_1403D0290* pNext;                // 0x310
};

struct Game_1403D0290
{
    char pad0000[0x21D8];
    Marker_1403D0290** ppMarkers;           // 0x21D8
};

// 0x00000001403D0290
int sub_00000001403D0290(Game_1403D0290* pGame, D2UnitStrc* pUnit)
{
    if (pGame->ppMarkers)
    {
        for (Marker_1403D0290* pMarker = *pGame->ppMarkers; pMarker; pMarker = pMarker->pNext)
        {
            if (pMarker->nType != 4)
                continue;
            if (!pMarker->bSpawned)
            {
                int nX = pMarker->nX;
                int nY = pMarker->nY;
                D2ActiveRoomStrc* pRoom = sub_0000000140255D60(UNITS_GetRoom(pUnit), nX + 1, nY + 1);
                if (!pRoom)
                {
                    pMarker->nX += 3;
                    pMarker->nY += 3;
                }
                else
                {
                    Spawned_1403D0290* pSpawned = (Spawned_1403D0290*)AllocUnit(2, 0xBD, nX + 1, nY + 1, (Game*)pGame, (Room*)pRoom, 1, 1, 0, 0);
                    if (pSpawned)
                    {
                        pMarker->bSpawned = true;
                        pMarker->nUnitId = pSpawned->nUnitId;
                    }
                }
            }
            break;
        }
    }
    return 1;
}
