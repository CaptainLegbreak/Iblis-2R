// Level translation: the signed distance from a position to the nearest edge shared with a neighbouring room.
#include <algorithm>
#include <cmath>

struct D2UnitStrc;
struct D2ActiveRoomStrc;

struct RoomData;

struct RoomList_1404BA510
{
    RoomData** ppRooms;                     // 0x00
    unsigned long long nCount;              // 0x08

    RoomData** begin() const { return ppRooms; }
    RoomData** end() const { return ppRooms + nCount; }
};

struct RoomData
{
    char _unk0x00[0x10];
    RoomList_1404BA510 tNeighbors;          // 0x10
    char _unk0x20[0x40];
    int nX;                                 // 0x60
    int nY;                                 // 0x64
    char _unk0x68[0x1B8 - 0x68];
    unsigned long long nKey;                // 0x1B8
};

struct D2ActiveRoomStrc
{
    char _unk0x00[0x18];
    RoomData* data;                         // 0x18
};

struct Record_1404C98C0
{
    unsigned long long nId;                 // 0x00
    char _unk0x08[0x20];
    float aEdge[4];                         // 0x28
    float fOffset;                          // 0x38
    char _unk0x3C[0x2B0 - 0x3C];
};

struct RecordArray_1404C98C0
{
    Record_1404C98C0* pRecords;             // 0x00
    unsigned long long nCount;              // 0x08
};

struct Translation_1404BA510
{
    char _unk0x00[0x68];
    RecordArray_1404C98C0 tRecords;         // 0x68
};

D2UnitStrc* sub_000000014006B290(int nId);   // 0x000000014006B290
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
Record_1404C98C0* sub_00000001404C98C0(const RecordArray_1404C98C0* pArray, const unsigned long long* pKey);   // 0x00000001404C98C0

extern int g_PlayerIndex;   // 0x0000000141DD2314

static inline Record_1404C98C0* FindRecord(Translation_1404BA510* pTranslation, const unsigned long long& nKey)
{
    Record_1404C98C0* pEnd = pTranslation->tRecords.pRecords + pTranslation->tRecords.nCount;
    Record_1404C98C0* pRecord = sub_00000001404C98C0(&pTranslation->tRecords, &nKey);
    if (pRecord == pEnd || nKey < pRecord->nId)
        return nullptr;
    return pRecord;
}

static inline RoomData* GetPlayerRoomData()
{
    D2UnitStrc* pPlayer = sub_000000014006B290(g_PlayerIndex);
    D2ActiveRoomStrc* pRoom = pPlayer ? UNITS_GetRoom(pPlayer) : nullptr;
    return pRoom->data;
}

// 0x00000001404BA510
float sub_00000001404BA510(Translation_1404BA510* pTranslation, RoomData* pRoom, const float* pPosition)
{
    float fBest = 0.0f;
    RoomData** ppFound;

    ppFound = std::find_if(pRoom->tNeighbors.begin(), pRoom->tNeighbors.end(), [&](RoomData* p) { return p->nX < pRoom->nX && p->nY == pRoom->nY; });
    if (ppFound != pRoom->tNeighbors.end())
    {
        RoomData* pNeighbor = *ppFound;
        Record_1404C98C0* pRecord = FindRecord(pTranslation, pNeighbor->nKey);
        if (pRecord)
        {
            const float fDistance = pRecord->aEdge[2] - pPosition[0] + pRecord->fOffset;
            if (GetPlayerRoomData() == pNeighbor)
                return fDistance;
            if (fabsf(fDistance) > fabsf(fBest))
                fBest = fDistance;
        }
    }

    ppFound = std::find_if(pRoom->tNeighbors.begin(), pRoom->tNeighbors.end(), [&](RoomData* p) { return p->nX == pRoom->nX && p->nY < pRoom->nY; });
    if (ppFound != pRoom->tNeighbors.end())
    {
        RoomData* pNeighbor = *ppFound;
        Record_1404C98C0* pRecord = FindRecord(pTranslation, pNeighbor->nKey);
        if (pRecord)
        {
            const float fDistance = pRecord->aEdge[3] - pPosition[1] + pRecord->fOffset;
            if (GetPlayerRoomData() == pNeighbor)
                return fDistance;
            if (fabsf(fDistance) > fabsf(fBest))
                fBest = fDistance;
        }
    }

    ppFound = std::find_if(pRoom->tNeighbors.begin(), pRoom->tNeighbors.end(), [&](RoomData* p) { return p->nX > pRoom->nX && p->nY == pRoom->nY; });
    if (ppFound != pRoom->tNeighbors.end())
    {
        RoomData* pNeighbor = *ppFound;
        Record_1404C98C0* pRecord = FindRecord(pTranslation, pNeighbor->nKey);
        if (pRecord)
        {
            const float fDistance = pRecord->aEdge[0] - pPosition[2] + pRecord->fOffset;
            if (GetPlayerRoomData() == pNeighbor)
                return fDistance;
            if (fabsf(fDistance) > fabsf(fBest))
                fBest = fDistance;
        }
    }

    ppFound = std::find_if(pRoom->tNeighbors.begin(), pRoom->tNeighbors.end(), [&](RoomData* p) { return p->nX == pRoom->nX && p->nY > pRoom->nY; });
    if (ppFound != pRoom->tNeighbors.end())
    {
        RoomData* pNeighbor = *ppFound;
        Record_1404C98C0* pRecord = FindRecord(pTranslation, pNeighbor->nKey);
        if (pRecord)
        {
            const float fDistance = pRecord->aEdge[1] - pPosition[3] + pRecord->fOffset;
            if (GetPlayerRoomData() == pNeighbor)
                return fDistance;
            if (fabsf(fDistance) > fabsf(fBest))
                fBest = fDistance;
        }
    }

    return fBest;
}
