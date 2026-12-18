struct D2HirelingTxt
{
    unsigned short wVersion;
    char pad2[2];
    int nId;
    char pad8[0x14];
    int nHirelingLevel;
    char pad20[0x130];
};
struct D2DataTables
{
    char pad0[0x520];
    const D2HirelingTxt* pHirelings;
    unsigned long long nHirelings;
    char pad530[8];
    int classic[256], expansion[256];
};
D2DataTables* DATATBLS_GetDataTables(unsigned char); // 0x0000000140300A90
// D2MOO's hireling ID/level selection, adapted to the D2R full-vector scan.
// 0x00000001403965D0
const D2HirelingTxt* sub_00000001403965D0(unsigned char nDataSet, int bExpansion, int nId, int nLevel)
{
    const D2DataTables* pTables = DATATBLS_GetDataTables(nDataSet);
    const D2HirelingTxt* pBest = nullptr;
    if (nId < 256)
    {
        const unsigned short nVersion = bExpansion ? 100 : 0;
        const long long nIndex = static_cast<long long>(nId) + (bExpansion ? 0x24e : 0x14e);
        if (reinterpret_cast<const int*>(pTables)[nIndex] >= 0)
        {
            const D2HirelingTxt* pRow = pTables->pHirelings;
            const D2HirelingTxt* pEnd = pRow + pTables->nHirelings;
            if (pRow != pEnd)
                do
                {
                    if (pRow->nId == nId && pRow->wVersion == nVersion)
                    {
                        if (pBest && pRow->nHirelingLevel > nLevel)
                            return pBest;
                        pBest = pRow;
                    }
                } while (++pRow != pEnd);
            return pBest;
        }
    }
    return nullptr;
}

