// 0x0000000140438570  Source/D2Game/Skills/Skills.cpp
// Applies a list of (id, value) pairs to a unit through 0x140438230 (D2RCore's ApplyBindDemonBoundStats calls it),
// unless 0x1405884F0 handles the whole set. Ids below 0 and values not above 0 are skipped.
// D2RLoader moved two stack-argument stores of this function into code caves; they are written here as the
// original stores.

struct D2GameStrc;
struct D2UnitStrc;

bool sub_00000001405884F0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nParam2, int nParam3, int nParam1);   // 0x00000001405884F0
void sub_0000000140438230(D2GameStrc* pGame, D2UnitStrc* pUnit, int nId, int nParam1, int nUnused1, int nUnused2, int nValue, int nParam2, int nParam3, void* pUnused);   // 0x0000000140438230

// 0x0000000140438570
void sub_0000000140438570(D2GameStrc* pGame, D2UnitStrc* pUnit, int nParam1, int nParam2, int nParam3, const short* pIds, const short* pValues, int nCount)
{
    if (nCount <= 0)
    {
        return;
    }

    if (sub_00000001405884F0(pGame, pUnit, nParam2, nParam3, nParam1))
    {
        return;
    }

    for (int i = 0; i < nCount; ++i)
    {
        if (pIds[i] >= 0 && pValues[i] > 0)
        {
            sub_0000000140438230(pGame, pUnit, pIds[i], nParam1, 0, 0, pValues[i], nParam2, nParam3, nullptr);
        }
    }
}
