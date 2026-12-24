#pragma pack(push, 4)
struct Unk14092F830Value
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

extern unsigned char g_0000000141C1C4E8;   // 0x0000000141C1C4E8

// 0x000000014092F830
Unk14092F830Value* sub_000000014092F830(void* pThis, Unk14092F830Value* pValue)
{ Unk14092F830Value*& l_pValue = pValue;
    l_pValue->uValue.n = 0;
    l_pValue->w0C = 0;
    l_pValue->nType = 1;
    l_pValue->uValue.b = g_0000000141C1C4E8;
    return l_pValue;
}
