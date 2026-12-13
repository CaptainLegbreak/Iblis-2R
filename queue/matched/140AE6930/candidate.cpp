// Reads a resource header's value and says whether the header is a valid "ResB" record of kind 1 to 3.
struct Header_0000000140AE6930
{
    unsigned short nSize;
    char unk0x02[2];
    unsigned char aTag[4];
    unsigned char aMagic[4];
    unsigned int nValue;
};

// 0x0000000140AE6930
bool sub_0000000140AE6930(unsigned int* pValue, void* pUnused1, void* pUnused2, const Header_0000000140AE6930* pHeader)
{
    *pValue = pHeader->nValue;
    if (pHeader->nSize < 0x14 || pHeader->aTag[0] != 0 || pHeader->aTag[1] != 0 || pHeader->aTag[2] != 2
        || pHeader->aMagic[0] != 'R' || pHeader->aMagic[1] != 'e' || pHeader->aMagic[2] != 's' || pHeader->aMagic[3] != 'B')
    {
        return false;
    }
    unsigned char nKind = (unsigned char)pHeader->nValue;
    if (nKind < 1 || nKind > 3)
    {
        return false;
    }
    return true;
}
