// 0x00000001400D5AD0  is the target in sight of the unit and nearer than the owner's range (plus the extra range
// the distance check reports)?
struct Path { unsigned short pad, x, pad2, y; char pad3[8]; int staticX, staticY; };
struct D2UnitStrc { int type; char pad[0x34]; Path* path; };
inline int GetY(D2UnitStrc* unit) { switch (unit->type) { case 2: case 4: case 5: return unit->path->staticY; default: if (unit->path) return unit->path->y; return 0; } }
inline int GetX(D2UnitStrc* unit) { switch (unit->type) { case 2: case 4: case 5: return unit->path->staticX; default: if (unit->path) return unit->path->x; return 0; } }

int sub_000000014024D8F0(int x, int y, D2UnitStrc* unit, unsigned mask);   // 0x000000014024D8F0
int sub_00000001402817F0(D2UnitStrc* first, D2UnitStrc* second);   // 0x00000001402817F0
int UNITS_IsInMeleeRange(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nFlags, int* pExtra);   // 0x000000014023C6E0

struct Owner_1400D5AD0
{
    char pad000[0xCF0];
    int nRange;                         // 0xCF0
};

// 0x00000001400D5AD0
bool sub_00000001400D5AD0(Owner_1400D5AD0* pOwner, D2UnitStrc* pUnit, D2UnitStrc* pTarget)
{
    int nY = GetY(pTarget);
    int nX = GetX(pTarget);
    if (sub_000000014024D8F0(nX, nY, pUnit, 1))
    {
        const int nRange = pOwner->nRange;
        int nDistance = sub_00000001402817F0(pUnit, pTarget);
        int nExtra = 0;
        UNITS_IsInMeleeRange(pUnit, pTarget, 0, &nExtra);
        return nDistance < nRange + nExtra;
    }
    return false;
}
