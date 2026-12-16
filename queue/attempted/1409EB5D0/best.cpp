// Binary search over a big-endian table: a 32-bit count, then 5-byte records of a 24-bit key and a 16-bit value.
// Returns the key's value, or 0 when the key is missing.
// 0x00000001409EB5D0
unsigned int sub_00000001409EB5D0(const unsigned char* pTable, unsigned int nKey)
{
    const unsigned char* pRecords = pTable + 4;
    unsigned int nLow = 0;
    unsigned int nHigh = (((((pTable[0] << 8) | pTable[1]) << 8) | pTable[2]) << 8) | pTable[3];
    while (nLow < nHigh)
    {
        unsigned int nMid = (nLow + nHigh) >> 1;
        const unsigned char* pRecord = pRecords + nMid * 5;
        unsigned int nRecordKey = (((pRecord[0] << 8) | pRecord[1]) << 8) | pRecord[2];
        if (nKey < nRecordKey)
            nHigh = nMid;
        else if (nKey > nRecordKey)
            nLow = nMid + 1;
        else
            return (pRecord[3] << 8) | pRecord[4];
    }
    return 0;
}
