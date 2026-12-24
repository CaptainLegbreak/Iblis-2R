struct Reader_0000000140977A00 { char pad0[0x18]; const unsigned char* pData; char pad20[8]; bool bDone; char pad29[0x38 - 0x29]; unsigned int nValue; };

// 0x0000000140977A00
int sub_0000000140977A00(Reader_0000000140977A00* pReader, const unsigned char* pData)
{
    pReader->pData = pData;
    unsigned int nValue = (((((pData[0xC] << 8) | pData[0xD]) << 8) | pData[0xE]) << 8) | pData[0xF];
    pReader->bDone = false;
    pReader->nValue = nValue;
    return 0;
}
