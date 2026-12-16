struct Unk1400DB600
{
    char* pText;                            // 0x00
    unsigned __int64 nLength;               // 0x08
    unsigned __int64 nCapacity;             // 0x10
    char aBuffer[0x9A];                     // 0x18

    Unk1400DB600();   // 0x00000001400DB600
};

struct Unk1404C6AD0
{
    Unk1400DB600 aStrings[16];              // 0x000
    unsigned char aData[0xE0];              // 0xB80
    int nC60;                               // 0xC60
    int aC64[16];                           // 0xC64
    void* pCA8;                             // 0xCA8

    Unk1404C6AD0();
};

// 0x00000001404C6AD0
Unk1404C6AD0::Unk1404C6AD0() : aData(), nC60(0), aC64(), pCA8(nullptr)
{
}
