struct sub_00000001417CE260_Record
{
    void* pUnknown;                                  // +0x00
    void* pValue;                                    // +0x08
};

void* sub_00000001417CDE50(void* pArg1, void* pArg2, sub_00000001417CE260_Record* pRecord, void* pValue, int nArg5, unsigned char nArg6);   // 0x00000001417CDE50

// 0x00000001417CE260
void* sub_00000001417CE260(void* pArg1, void* pArg2, sub_00000001417CE260_Record* pRecord, unsigned char nArg6)
{
    return sub_00000001417CDE50(pArg1, pArg2, pRecord, pRecord->pValue, 1, nArg6);
}
