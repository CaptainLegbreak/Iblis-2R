// The sort predicate (a lambda capturing a point by value) behind the checked comparison 0x1400F08F0: orders units
// by their squared distance to the point (client coordinates). Written as a function on the closure.

struct D2UnitStrc;

int UNITS_GetClientCoordX(const D2UnitStrc* pUnit);   // 0x000000014034AF60
int UNITS_GetClientCoordY(const D2UnitStrc* pUnit);   // 0x000000014034AFB0

struct sub_00000001400F08F0_Predicate
{
    int nX;                                            // +0x00
    int nY;                                            // +0x04
};

static inline int sub_00000001400F10D0_GetDistanceSq(const D2UnitStrc* pUnit, int nX, int nY)
{
    const int nDistX = UNITS_GetClientCoordX(pUnit) - nX;
    const int nDistY = UNITS_GetClientCoordY(pUnit) - nY;
    return nDistX * nDistX + nDistY * nDistY;
}

// 0x00000001400F10D0
bool sub_00000001400F10D0(const sub_00000001400F08F0_Predicate* pComp, D2UnitStrc* pLeft, D2UnitStrc* pRight)
{
    return sub_00000001400F10D0_GetDistanceSq(pLeft, pComp->nX, pComp->nY) < sub_00000001400F10D0_GetDistanceSq(pRight, pComp->nX, pComp->nY);
}
