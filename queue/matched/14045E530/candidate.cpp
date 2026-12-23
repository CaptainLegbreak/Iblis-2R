struct Defaults_140377340_14045D090;
struct Unit;
int sub_000000014045D090(Defaults_140377340_14045D090* pGame, Unit* pOwner, Unit* pUnit, int nLevel, int nBonus);   // 0x000000014045D090
void sub_000000014045C8F0(void* p1, void* p2, void* p3, int n4, int n5, int n6, int n7);   // 0x000000014045C8F0
void sub_000000014045C270(Unit*caster,Unit*unit);   // 0x000000014045C270
// 0x000000014045E530
void sub_000000014045E530(void* p1, void* p2, void* p3, int n4, int n5, int n6)
{
    sub_000000014045D090((Defaults_140377340_14045D090*)p1, (Unit*)p2, (Unit*)p3, 0, n5);
    sub_000000014045C8F0(p1, p2, p3, n4, n5, n6, 0);
    sub_000000014045C270((Unit*)p2, (Unit*)p3);
}
