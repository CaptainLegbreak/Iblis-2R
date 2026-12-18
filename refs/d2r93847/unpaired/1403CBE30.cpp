struct D2MonStats2Txt { unsigned char pad0[0x15]; unsigned char nComponentCount[16]; unsigned char pad25; unsigned char aComponents[16][12]; };
const D2MonStats2Txt* DATATBLS_GetMonStats2TxtRecord(unsigned char, int); // 0x00000001400975B0
unsigned sub_0000000140300780(unsigned char, unsigned long long); // 0x0000000140300780
// 0x00000001403CBE30
unsigned MONSTERRAND_GetComponentVariant(unsigned char nDataSet, int nMonsterId, unsigned nComponent, unsigned nVariant)
{
    if (nComponent >= 16)
        return 0;
    const D2MonStats2Txt* pStats = DATATBLS_GetMonStats2TxtRecord(nDataSet, nMonsterId);
    if (pStats)
    {
        const unsigned nCount = pStats->nComponentCount[nComponent];
        if (nCount > nVariant)
            return sub_0000000140300780(nDataSet, pStats->aComponents[nComponent][nVariant]);
    }
    return 0;
}
