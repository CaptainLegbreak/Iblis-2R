struct D2MissilesTxtRecordView
{
    unsigned char pad0[0x10C];
    unsigned char nField10C;
};

const D2MissilesTxtRecordView* DATATBLS_GetMissilesTxtRecord(int nDataSet, int nMissileId); // 0x0000000140166040

// Read the byte field without assigning game semantics to its offset.
// 0x00000001403BB060
unsigned char MISSILE_GetRecordField10C(int nDataSet, int nMissileId)
{
    const auto* pRecord = DATATBLS_GetMissilesTxtRecord(nDataSet, nMissileId);
    if (!pRecord)
        return 0;
    return pRecord->nField10C;
}

