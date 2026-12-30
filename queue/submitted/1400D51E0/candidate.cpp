#include <algorithm>
struct Point_1400D51E0
{
    float x;                                // 0x00
    float y;                                // 0x04
    Point_1400D51E0() = default;
    Point_1400D51E0(float fX, float fY) : x(fX), y(fY) {}
    Point_1400D51E0 operator*(float f) const { return Point_1400D51E0(x * f, y * f); }
    Point_1400D51E0 operator+(const Point_1400D51E0& t) const { return Point_1400D51E0(x + t.x, y + t.y); }
};
struct Settings_077F30
{
    char pad00[0x08];
    int n08;                                // 0x08
};
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448
extern unsigned int g_0000000141C79000[8];   // 0x0000000141C79000
struct Unit
{
    int dwUnitType;                         // 0x00
    int nClassId;                           // 0x04
    unsigned int id;                        // 0x08
};
struct Player_1400D51E0
{
    char pad00[0x24];
    int nSkill;                             // 0x24
    char pad28[0x20];
    int nStart;                             // 0x48
    int nState;                             // 0x4C
    char pad50[0x68];
};
struct Skill_1400D51E0
{
    char pad00[0x24];
    int nDelay;                             // 0x24
    char pad28[0x50];
};
struct Registry_1400BD800
{
    char pad0000[0xD28];
    Player_1400D51E0 tSlots[8];           // 0x0D28
    char pad12E8[0x328];
    Skill_1400D51E0* pTable;               // 0x1610
};
Registry_1400BD800* sub_00000001400BD800();   // 0x00000001400BD800
struct Record_1400C09B0 { int n00; int n04; };
struct Owner_1400C09B0;
Record_1400C09B0* sub_00000001400C09B0(Owner_1400C09B0*, int);   // 0x00000001400C09B0
float sub_00000001400C1C10(Registry_1400BD800* pRegistry, Unit* pUnit, bool bFlag);   // 0x00000001400C1C10
float sub_00000001400C1DE0(Registry_1400BD800* pRegistry, Unit* pUnit);   // 0x00000001400C1DE0

inline unsigned int GetPlayerIndex(Unit* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 0)
    {
        const unsigned int nId = pUnit->id;
        for (unsigned int i = 0; i < 8; ++i)
        {
            if (g_0000000141C79000[i] == nId)
                return i;
        }
    }
    return 0xFFFFFFFF;
}
inline int GetTimeLeft(Registry_1400BD800* pRegistry, unsigned int nPlayer)
{
    int nLeft = 0;
    Player_1400D51E0& tPlayer = pRegistry->tSlots[nPlayer];
    if (tPlayer.nStart != 0)
    {
        nLeft = g_0000000141D22448->n08 - tPlayer.nStart;
        if (pRegistry->pTable[tPlayer.nSkill].nDelay > 0)
            nLeft = std::max(0, nLeft - pRegistry->pTable[tPlayer.nSkill].nDelay);
    }
    return nLeft;
}
struct Anchors_1400D51E0
{
    char pad000[0xC2C];
    float fX;                               // 0xC2C
    float fY;                               // 0xC30

    Point_1400D51E0 GetPosition(Unit* pUnit, Point_1400D51E0 tBase, Point_1400D51E0 tOffset);
};

// Where a player's marker goes: a base point and an offset that the player's skill scales.
// 0x00000001400D51E0
Point_1400D51E0 Anchors_1400D51E0::GetPosition(Unit* pUnit, Point_1400D51E0 tBase, Point_1400D51E0 tOffset)
{
    Point_1400D51E0 tResult{};
    Registry_1400BD800* pRegistry = sub_00000001400BD800();
    const unsigned int nPlayer = GetPlayerIndex(pUnit);
    float fScale = sub_00000001400C1C10(pRegistry, pUnit, false);
    const int nLeft = GetTimeLeft(pRegistry, nPlayer);
    switch (sub_00000001400C09B0(reinterpret_cast<Owner_1400C09B0*>(pRegistry), pRegistry->tSlots[nPlayer].nSkill)->n00)
    {
    case 2:
        if (nLeft > 0 && pRegistry->tSlots[nPlayer].nState == 1)
        {
            tResult.x = fX;
            tResult.y = fY;
        }
        else
        {
            tResult.x = tBase.x + tOffset.x * fScale;
            tResult.y = tBase.y + tOffset.y * fScale;
        }
        break;
    case 1:
        if (nLeft > 0)
            fScale = sub_00000001400C1DE0(pRegistry, pUnit);
        tResult = tBase + tOffset * fScale;
        break;
    case 0:
    default:
        tResult = tBase + tOffset * fScale;
        break;
    }
    return tResult;
}
