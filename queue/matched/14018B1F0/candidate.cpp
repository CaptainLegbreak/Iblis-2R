struct Unit_14018B1F0 { char pad[0x124]; unsigned int dwFlags; unsigned int dwFlagsEx; };

// 0x000000014018B1F0
void sub_000000014018B1F0(Unit_14018B1F0* pUnit)
{
    if (pUnit)
    {
        pUnit->dwFlagsEx |= 0x40000;
        pUnit->dwFlags |= 0x20;
    }
}
