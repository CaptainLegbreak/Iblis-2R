// The first byte of entry nIndex of the unit's gfx data (2-byte entries), or 0 when it has none.

struct D2UnitStrc;

struct sub_0000000140194C00_Entry
{
    unsigned char nValue;                            // +0x00
    unsigned char nUnknown0x01;                      // +0x01
};

struct D2UnitGfxDataStrc;

D2UnitGfxDataStrc* sub_000000014009A600(D2UnitStrc* pUnit);   // 0x000000014009A600

// 0x0000000140194C00
unsigned char sub_0000000140194C00(D2UnitStrc* pUnit, unsigned int nIndex)
{
    D2UnitGfxDataStrc* pGfxData = sub_000000014009A600(pUnit);
    if (!pGfxData)
    {
        return 0;
    }

    return ((sub_0000000140194C00_Entry*)pGfxData)[nIndex].nValue;
}
