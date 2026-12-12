struct Unit_1401CD6D0 { char pad[0x124]; unsigned int dwFlags; unsigned int dwFlagsEx; };

// 0x00000001401CD6D0
void sub_00000001401CD6D0(Unit_1401CD6D0* pUnit)
{
    if (pUnit)
    {
        pUnit->dwFlagsEx |= 0x40000;
        pUnit->dwFlags |= 0x20;
    }
}
