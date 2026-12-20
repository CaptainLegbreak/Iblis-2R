extern "C" float atan2f(float, float);
float PATH_WrapDirectionValue(float, float, float); // 0x000000014026A2F0

extern const int g_000000014165AC38[];   // 0x000000014165AC38

inline const float& Clamp_1402D49E0(const float& value, const float& low, const float& high)
{
    return value < low ? low : (value > high ? high : value);
}

struct BitWriter_1402D49E0
{
    unsigned char* pCurrent;                // 0x00, the byte being filled
    unsigned long long nCapacityBits;       // 0x08
    long long nBytePos;                     // 0x10
    unsigned long long nBitPos;             // 0x18
    int bFull;                              // 0x20

    BitWriter_1402D49E0(unsigned char* pBuffer, unsigned long long nBytes)
        : pCurrent(pBuffer), nCapacityBits(nBytes * 8), nBytePos(0), nBitPos(0), bFull(0)
    {
    }

    __forceinline void Write(int nValue, unsigned long long nBits)
    {
        if (nBytePos * 8 + nBitPos + nBits > nCapacityBits)
        {
            nBytePos = static_cast<int>(nCapacityBits >> 3);
            nBitPos = 0;
            bFull = 1;
            return;
        }

        if (!nBitPos)
            *pCurrent = 0;

        while (nBits)
        {
            unsigned long long nFree = 8 - nBitPos;
            unsigned long long nCount = nFree <= nBits ? nFree : nBits;
            *pCurrent |= static_cast<unsigned char>((g_000000014165AC38[nCount] & nValue) << nBitPos);
            nBitPos += nCount;
            if (nBitPos != 8)
                return;
            ++nBytePos;
            unsigned char* pNext = pCurrent + 1;
            pCurrent = pNext;
            nBitPos = 0;
            if (static_cast<unsigned long long>(nBytePos * 8) < nCapacityBits)
                *pNext = 0;
            nValue >>= nCount;
            nBits -= nCount;
        }
    }
};

// Packs a direction (10 bits over the full circle), a magnitude clamped to [0, 1] (5 bits) and a flag into 16 bits.
// 0x00000001402D49E0
unsigned short sub_00000001402D49E0(const float* pDirection, float fMagnitude, bool bFlag)
{
    const float fSteps = 1024.0f;
    float fAngle = atan2f(pDirection[1], pDirection[0]);
    fAngle = PATH_WrapDirectionValue(fAngle, -3.1415927410125732f, 3.1415927410125732f);
    float fScaled = (fAngle - (-3.1415927410125732f)) * 162.9746551513672f + 0.0f;
    int nDirection = (int)Clamp_1402D49E0(fScaled, 0.0f, fSteps);
    const float fOne = 1.0f;
    int nMagnitude = (int)(Clamp_1402D49E0(fMagnitude, 0.0f, fOne) * 31.0f);

    unsigned char aBuffer[2];
    BitWriter_1402D49E0 writer(aBuffer, sizeof(aBuffer));
    writer.Write(nDirection, 10);
    writer.Write(nMagnitude, 5);
    writer.Write(bFlag, 1);
    return *reinterpret_cast<unsigned short*>(aBuffer);
}
