struct sub_0000000140510B80_Record
{
    void* pUnknown;                                  // +0x00
    int nValue;                                      // +0x08
};

sub_0000000140510B80_Record* sub_000000014034AE40(void* pUnit);   // 0x000000014034AE40

// 0x0000000140510B80
int sub_0000000140510B80(void* pUnit)
{
    sub_0000000140510B80_Record* pRecord = sub_000000014034AE40(pUnit);
    if (pRecord)
    {
        return pRecord->nValue;
    }

    return -1;
}
