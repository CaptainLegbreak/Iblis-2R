// 0x0000000140215B80: runs the first object's step on the unit, takes the unit's result, then either runs the
// second object's step with the given mode or, without one, refreshes the unit's stats by its table index.

struct Unit
{
    char aUnk000[0x88];
    void* stats;                            // 0x088
    char aUnk090[0x1BD - 0x90];
    unsigned char tableIndex;                    // 0x1BD
};

void sub_0000000140254D30(void* pObject, Unit* pUnit, int nMode);   // 0x0000000140254D30
int sub_00000001402563C0(Unit* pUnit);   // 0x00000001402563C0
void sub_0000000140252850(unsigned char tableIndex, void* stats);   // 0x0000000140252850

// 0x0000000140215B80
int sub_0000000140215B80(void* pFirst, Unit* pUnit, void* pSecond, int nMode)
{
    sub_0000000140254D30(pFirst, pUnit, 1);
    int nResult = sub_00000001402563C0(pUnit);
    if (!pSecond)
    {
        if (pUnit && pUnit->stats)
            sub_0000000140252850(pUnit->tableIndex, pUnit->stats);
    }
    else
    {
        sub_0000000140254D30(pSecond, pUnit, nMode);
    }
    return nResult;
}
