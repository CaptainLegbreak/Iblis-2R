// Applies a packed unit request: refreshes the unit's position, then starts its action when both values are set.

struct Unit;
// the client's units: one hash table of 128 lists for each unit type
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
inline Unit* CLIENT_FindUnit(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}

struct sub_000000014006DF60_Object;
void sub_00000001400B2F80(sub_000000014006DF60_Object* pObject, int nFirst, int nSecond, int nThird, int nFourth, int nFifth);   // 0x00000001400B2F80
void MISSILE_DoSkillWithTempTarget(Unit* pUnit, int nFirst, int nSecond, Unit* pTarget, int nThird, int nFourth, unsigned short nFifth);   // 0x000000014018CEC0

#pragma pack(push, 1)
struct Request_1400E16D0
{
    unsigned char nCommand;                 // 0x00
    unsigned char nUnitType;                // 0x01
    int nUnitId;                            // 0x02
    unsigned short nSkill;                  // 0x06
    unsigned char aUnk08[2];                // 0x08
    unsigned char nLevel;                   // 0x0A
    unsigned short nFirst;                  // 0x0B
    unsigned short nSecond;                 // 0x0D
    unsigned short nX;                      // 0x0F
    unsigned short nY;                      // 0x11
    unsigned short nExtra;                  // 0x13
};
#pragma pack(pop)

struct Unit_1400E16D0
{
    unsigned int nUnitType;                 // 0x00
};

// 0x00000001400E16D0
void sub_00000001400E16D0(const Request_1400E16D0* pRequest)
{
    Unit* pUnit = CLIENT_FindUnit(pRequest->nUnitId, pRequest->nUnitType);
    if (!pUnit)
        return;
    if (reinterpret_cast<Unit_1400E16D0*>(pUnit)->nUnitType <= 1)
        sub_00000001400B2F80(reinterpret_cast<sub_000000014006DF60_Object*>(pUnit), pRequest->nX, pRequest->nY, 0, 0, 0);
    int nFirst = pRequest->nFirst;
    int nSecond = pRequest->nSecond;
    if (nFirst && nSecond)
        MISSILE_DoSkillWithTempTarget(pUnit, pRequest->nSkill, pRequest->nLevel, 0, nFirst, nSecond, pRequest->nExtra);
}
