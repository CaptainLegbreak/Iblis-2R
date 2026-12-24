struct Unit_14018B210 { char pad[0x124]; unsigned int dwFlags; unsigned int dwFlagsEx; };

// 0x000000014018B210
void sub_000000014018B210(Unit_14018B210* pUnit)
{
    if (pUnit)
    {
        pUnit->dwFlagsEx &= ~0x40000u;
        pUnit->dwFlags &= ~0x20u;
    }
}
