// 0x00000001401D2470: runs the first object's step on the unit, takes the unit's result, then either runs the
// second object's step with the given mode or, without one, refreshes the unit's stats by its table index.

struct Unit
{
    char aUnk000[0x88];
    void* stats;                            // 0x088
    char aUnk090[0x1BD - 0x90];
    unsigned char tableIndex;                    // 0x1BD
};

void sub_000000014020EEF0(void* pObject, Unit* pUnit, int nMode);   // 0x000000014020EEF0
int sub_000000014020FC00(Unit* pUnit);   // 0x000000014020FC00
void sub_000000014020D2B0(unsigned char tableIndex, void* stats);   // 0x000000014020D2B0

// 0x00000001401D2470
int sub_00000001401D2470(void* pFirst, Unit* pUnit, void* pSecond, int nMode)
{
    sub_000000014020EEF0(pFirst, pUnit, 1);
    int nResult = sub_000000014020FC00(pUnit);
    if (!pSecond)
    {
        if (pUnit && pUnit->stats)
            sub_000000014020D2B0(pUnit->tableIndex, pUnit->stats);
    }
    else
    {
        sub_000000014020EEF0(pSecond, pUnit, nMode);
    }
    return nResult;
}
