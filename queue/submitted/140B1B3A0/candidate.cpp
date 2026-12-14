struct Guid_140B1B3A0
{
    unsigned long long nLow;
    unsigned long long nHigh;
};

unsigned long long sub_0000000140BC6160(void* pOut, unsigned long long nOutSize, const char* pText, unsigned long long nLength);   // 0x0000000140BC6160

// Parses 32 hex digits after leading white space into a 16-byte id; true when the whole text was used.
// 0x0000000140B1B3A0
bool sub_0000000140B1B3A0(const char* pText, unsigned long long nLength, Guid_140B1B3A0* pOut)
{
    *pOut = Guid_140B1B3A0();
    const char* pEnd = pText + nLength;
    const char* p = pText;
    while (p != pEnd && (*p == ' ' || (unsigned char)(*p - 9) <= 4))
        ++p;
    unsigned long long nSkipped = p - pText;
    unsigned long long nUsed = sub_0000000140BC6160(pOut, 0x10, p, nLength - nSkipped) == 0x10 ? nSkipped + 0x20 : 0;
    return nUsed == nLength;
}
