// Applies a packed unit request: refreshes the unit's position, then starts its action when both values are set.

struct Unit;
Unit* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30

struct sub_0000000140077B70_Object;
void sub_00000001400CA530(sub_0000000140077B70_Object* pObject, int nFirst, int nSecond, int nThird, int nFourth, int nFifth);   // 0x00000001400CA530
void sub_00000001401CF330(Unit* pUnit, int nFirst, int nSecond, Unit* pTarget, int nThird, int nFourth, unsigned short nFifth);   // 0x00000001401CF330

#pragma pack(push, 1)
struct Request_1400FD880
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

struct Unit_1400FD880
{
    unsigned int nUnitType;                 // 0x00
};

// 0x00000001400FD880
void sub_00000001400FD880(const Request_1400FD880* pRequest)
{
    Unit* pUnit = sub_000000014006DD30(pRequest->nUnitId, pRequest->nUnitType);
    if (!pUnit)
        return;
    if (reinterpret_cast<Unit_1400FD880*>(pUnit)->nUnitType <= 1)
        sub_00000001400CA530(reinterpret_cast<sub_0000000140077B70_Object*>(pUnit), pRequest->nX, pRequest->nY, 0, 0, 0);
    int nFirst = pRequest->nFirst;
    int nSecond = pRequest->nSecond;
    if (nFirst && nSecond)
        sub_00000001401CF330(pUnit, pRequest->nSkill, pRequest->nLevel, 0, nFirst, nSecond, pRequest->nExtra);
}
