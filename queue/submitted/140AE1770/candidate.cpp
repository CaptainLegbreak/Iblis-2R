// True when the record's level for the given id lies in [+0x14, +0x18).
void* sub_0000000140ACF530(int* pnIndex);   // 0x0000000140ACF530
unsigned short sub_0000000140ACE010(void* pRecord, int nId);   // 0x0000000140ACE010

struct Record140AE1770
{
    char unk0x00[0x14];
    unsigned short nMin;        // 0x14
    char unk0x16[0x02];
    unsigned short nMax;        // 0x18
};

// 0x0000000140AE1770
bool sub_0000000140AE1770(void* pUnused, int nId, void* pUnused2)
{
    Record140AE1770* pRecord = 0;
    int nIndex = 0;
    Record140AE1770** ppRecord = (Record140AE1770**)sub_0000000140ACF530(&nIndex);
    if (ppRecord)
        pRecord = *ppRecord;
    if (nIndex > 0)
        return false;
    unsigned short nValue = sub_0000000140ACE010(pRecord, nId);
    return pRecord->nMin <= nValue && nValue < pRecord->nMax;
}
