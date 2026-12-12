struct Header_1409EB1C0
{
    unsigned char aBytes[10];
};

struct Reader_1409EB1C0
{
    char _pad00[0x18];
    const Header_1409EB1C0* pHeader;    // 0x18
    char _pad20[0x28 - 0x20];
    unsigned int nValue;                // 0x28
    unsigned int nOffset;               // 0x2C
    unsigned long long nPosition;       // 0x30
};

// 0x00000001409EB1C0
void sub_00000001409EB1C0(Reader_1409EB1C0* pReader, const Header_1409EB1C0* pHeader)
{
    pReader->pHeader = pHeader;
    pReader->nValue = (((((pHeader->aBytes[6] << 8) | pHeader->aBytes[7]) << 8) | pHeader->aBytes[8]) << 8) | pHeader->aBytes[9];
    pReader->nOffset = 0;
    pReader->nPosition = 0;
}
