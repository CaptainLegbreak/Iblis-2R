class Reader_14143ECD0
{
public:
    void* pVtbl;                        // 0x00
    unsigned short* pBegin;             // 0x08
    unsigned short* pCurrent;           // 0x10
    unsigned short* pEnd;               // 0x18
    unsigned short* pSourceBegin;       // 0x20
    unsigned short* pSourceEnd;         // 0x28
    char pad30[0x8];                    // 0x30
    unsigned short* pText;              // 0x38
    unsigned long long nLength;         // 0x40

    unsigned short sub_000000014143ECD0();
};

// Extends the text to the source length, then peeks the next character (0xFFFF at the end).
// 0x000000014143ECD0
unsigned short Reader_14143ECD0::sub_000000014143ECD0()
{
    const unsigned long long nSourceLength = pSourceEnd - pSourceBegin;
    if (nSourceLength > nLength)
    {
        pText[nSourceLength] = 0;
        nLength = nSourceLength;
    }
    pEnd = pBegin + nLength;
    if (pCurrent < pEnd)
        return *pCurrent;
    return 0xFFFF;
}
