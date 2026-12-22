#pragma pack(push, 4)
struct Unk1409A2470Value
{
    int nType;                              // 0x00
    union
    {
        unsigned char b;
        __int64 n;
    } uValue;                               // 0x04
    unsigned short w0C;                     // 0x0C
};
#pragma pack(pop)

extern unsigned char g_0000000141D0B6B8;   // 0x0000000141D0B6B8

// 0x00000001409A2470
Unk1409A2470Value* sub_00000001409A2470(void* pThis, Unk1409A2470Value* pValue)
{ Unk1409A2470Value*& l_pValue = pValue;
    l_pValue->uValue.n = 0;
    l_pValue->w0C = 0;
    l_pValue->nType = 1;
    l_pValue->uValue.b = g_0000000141D0B6B8;
    return l_pValue;
}
