extern "C" int __cdecl memcmp(const void* pBuf1, const void* pBuf2, unsigned long long nSize);

struct Key_0000000140B713A0
{
    unsigned char aHigh[5];                 // 0x00
    unsigned char aLow[4];                  // 0x05
};

// Orders two keys: ascending by the 5-byte part, then descending by the 4-byte part.
// 0x0000000140B713A0
bool sub_0000000140B713A0(const Key_0000000140B713A0* pLeft, const Key_0000000140B713A0* pRight)
{
    const int nHigh = memcmp(pLeft->aHigh, pRight->aHigh, sizeof(pLeft->aHigh));
    return nHigh < 0 || (nHigh <= 0 && memcmp(pRight->aLow, pLeft->aLow, sizeof(pLeft->aLow)) < 0);
}
