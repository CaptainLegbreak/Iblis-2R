struct Unit_1401CD6F0 { char pad[0x124]; unsigned int dwFlags; unsigned int dwFlagsEx; };

// 0x00000001401CD6F0
void sub_00000001401CD6F0(Unit_1401CD6F0* pUnit)
{
    if (pUnit)
    {
        pUnit->dwFlagsEx &= ~0x40000u;
        pUnit->dwFlags &= ~0x20u;
    }
}
