struct D2UnitStrc
{
    char unk0x00[0x124];
    unsigned int dwFlags;   // 0x124
};

// Whether a unit has flag 0x8000 (bit 15) set; 0 without a unit.
// 0x000000014027DB30
int sub_000000014027DB30(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return (pUnit->dwFlags >> 15) & 1;
}
