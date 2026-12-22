// 0x00000001400ED410  is the target in sight of the unit and nearer than the owner's range (plus the extra range
// the distance check reports)?
struct Path { unsigned short pad, x, pad2, y; char pad3[8]; int staticX, staticY; };
struct D2UnitStrc { int type; char pad[0x34]; Path* path; };
inline int GetY(D2UnitStrc* unit) { switch (unit->type) { case 2: case 4: case 5: return unit->path->staticY; default: if (unit->path) return unit->path->y; return 0; } }
inline int GetX(D2UnitStrc* unit) { switch (unit->type) { case 2: case 4: case 5: return unit->path->staticX; default: if (unit->path) return unit->path->x; return 0; } }

int sub_00000001402948B0(int x, int y, D2UnitStrc* unit, unsigned mask);   // 0x00000001402948B0
int sub_00000001402CACE0(D2UnitStrc* first, D2UnitStrc* second);   // 0x00000001402CACE0
int sub_0000000140283680(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nFlags, int* pExtra);   // 0x0000000140283680

struct Owner_1400ED410
{
    char pad000[0xCF0];
    int nRange;                         // 0xCF0
};

// 0x00000001400ED410
bool sub_00000001400ED410(Owner_1400ED410* pOwner, D2UnitStrc* pUnit, D2UnitStrc* pTarget)
{
    int nY = GetY(pTarget);
    int nX = GetX(pTarget);
    if (sub_00000001402948B0(nX, nY, pUnit, 1))
    {
        int nDistance = sub_00000001402CACE0(pUnit, pTarget);
        int nExtra = 0;
        sub_0000000140283680(pUnit, pTarget, 0, &nExtra);
        return nDistance < pOwner->nRange + nExtra;
    }
    return false;
}
