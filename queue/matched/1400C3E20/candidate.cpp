struct Unk1400C3E20
{
    char* pText;                            // 0x00
    unsigned __int64 nLength;               // 0x08
    unsigned __int64 nCapacity;             // 0x10
    char aBuffer[0x9A];                     // 0x18

    Unk1400C3E20();
};

// 0x00000001400C3E20
Unk1400C3E20::Unk1400C3E20()
{
    nLength = 0;
    pText = aBuffer;
    *pText = 0;
    nCapacity = 0x800000000000009AULL;
}
