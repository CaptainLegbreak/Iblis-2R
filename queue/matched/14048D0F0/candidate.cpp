// Upgrades a saved record's version (1 to 2, or 2 to 3 when allowed), then writes it to the output buffer twice:
// once with the checksum cleared to compute the checksum over the buffer's bytes, and once with the checksum set.
bool sub_000000014007D670();   // 0x000000014007D670

#pragma pack(push, 1)
struct Record_14048D0F0
{
    char pad00[0x0C];
    int nChecksum;                          // 0x0C
    char pad10[0xF8 - 0x10];
    unsigned char nVersion;                 // 0xF8
    char padF9[0x193 - 0xF9];
};
#pragma pack(pop)

struct Writer_14048D0F0
{
    void* pVtbl;                            // 0x00
    Record_14048D0F0** ppBuffer;            // 0x08
    int* pSize;                             // 0x10

    bool sub_000000014048D0F0(Record_14048D0F0* pRecord);
};

// 0x000000014048D0F0
bool Writer_14048D0F0::sub_000000014048D0F0(Record_14048D0F0* pRecord)
{
    unsigned char nVersion = pRecord->nVersion;
    if (nVersion == 1)
    {
        nVersion = 2;
    }
    else if (nVersion == 2)
    {
        if (!sub_000000014007D670())
            return false;
        nVersion = 3;
    }
    else
    {
        return true;
    }
    pRecord->nVersion = nVersion;
    int nChecksum = 0;
    pRecord->nChecksum = nChecksum;
    **ppBuffer = *pRecord;
    const unsigned char* pBytes = reinterpret_cast<const unsigned char*>(*ppBuffer);
    int nSize = *pSize;
    for (int i = 0; i < nSize; ++i)
        nChecksum = (nChecksum << 1) + ((unsigned int)nChecksum >> 31) + pBytes[i];
    pRecord->nChecksum = nChecksum;
    **ppBuffer = *pRecord;
    return true;
}
