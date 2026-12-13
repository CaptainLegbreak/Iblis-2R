struct sub_0000000140B08400_Header
{
    unsigned short nSize;                   // 0x00
    char pad0x02[0x02];
    unsigned char nFlag4;                   // 0x04
    unsigned char nFlag5;                   // 0x05
    char pad0x06[0x02];
    char aTag[4];                           // 0x08
    unsigned char nVersion;                 // 0x0C
};

// 0x0000000140B08400
bool sub_0000000140B08400(void* pUnk1, void* pUnk2, void* pUnk3, const sub_0000000140B08400_Header* pHeader)
{
    return pHeader->nSize >= 0x14
        && pHeader->nFlag4 == 0
        && pHeader->nFlag5 == 0
        && pHeader->aTag[0] == 'N'
        && pHeader->aTag[1] == 'r'
        && pHeader->aTag[2] == 'm'
        && pHeader->aTag[3] == '2'
        && pHeader->nVersion == 2;
}
