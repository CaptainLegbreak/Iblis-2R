struct sub_0000000140B111C0_Header
{
    unsigned short nSize;                   // 0x00
    char pad0x02[0x02];
    unsigned char nFlag4;                   // 0x04
    unsigned char nFlag5;                   // 0x05
    char pad0x06[0x02];
    char aTag[4];                           // 0x08
    unsigned char nVersion;                 // 0x0C
};

// 0x0000000140B111C0
bool sub_0000000140B111C0(void* pUnk1, void* pUnk2, void* pUnk3, const sub_0000000140B111C0_Header* pHeader)
{
    return pHeader->nSize >= 0x14
        && pHeader->nFlag4 == 0
        && pHeader->nFlag5 == 0
        && pHeader->aTag[0] == 'u'
        && pHeader->aTag[1] == 'n'
        && pHeader->aTag[2] == 'a'
        && pHeader->aTag[3] == 'm'
        && pHeader->nVersion == 1;
}
