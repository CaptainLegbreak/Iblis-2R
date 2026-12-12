struct Font_1409E9D10 { char unk0x00[0x18]; const unsigned char* pTable; };
inline unsigned int ReadBE16_1409E9D10(const unsigned char* p) { return (p[0] << 8) | p[1]; }
// 0x00000001409E9D10
unsigned int sub_00000001409E9D10(Font_1409E9D10* pFont, unsigned int nCode)
{
    const unsigned char* pTable = pFont->pTable;
    unsigned int nFirst = ReadBE16_1409E9D10(pTable + 6);
    const unsigned char* pEntries = pTable + 0xA;
    nCode -= nFirst;
    if (nCode < ReadBE16_1409E9D10(pEntries - 2))
        return (pEntries[nCode * 2] << 8) | pEntries[nCode * 2 + 1];
    return 0;
}
