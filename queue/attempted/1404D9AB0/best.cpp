// Upgrades a saved record's version: sets its flag 0x20 and makes it version 2, or makes a flagged one version 3 when that is
// allowed. Then writes it to the output buffer twice: once with the checksum cleared to compute the checksum over the buffer's
// bytes, and once with the checksum set (as 0x1404D9910 does for another record).
bool sub_000000014008C7B0();   // 0x000000014008C7B0

#pragma pack(push, 1)
struct Record_1404D9AB0
{
    char pad00[0x0C];
    int nChecksum;                          // 0x0C
    char pad10[0x24 - 0x10];
    unsigned int nFlags;                    // 0x24
    char pad28[0xD0 - 0x28];
    unsigned char nVersion;                 // 0xD0
    char padD1[0x14F - 0xD1];
};
#pragma pack(pop)

struct Writer_1404D9AB0
{
    void* pVtbl;                            // 0x00
    Record_1404D9AB0** ppBuffer;            // 0x08
    int* pSize;                             // 0x10

    bool sub_00000001404D9AB0(Record_1404D9AB0* pRecord);
};

// 0x00000001404D9AB0
bool Writer_1404D9AB0::sub_00000001404D9AB0(Record_1404D9AB0* pRecord)
{
    unsigned char nVersion;
    if (!(pRecord->nFlags & 0x20))
    {
        pRecord->nFlags |= 0x20;
        nVersion = 2;
    }
    else
    {
        if (!sub_000000014008C7B0())
            return false;
        nVersion = 3;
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
