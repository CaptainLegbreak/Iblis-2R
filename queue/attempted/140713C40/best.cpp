// Writes a length-delimited field to the output array: the tag, the text's length, then its bytes.
extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memcpy)

unsigned char* sub_0000000140A6B9B0(unsigned int nValue, unsigned char* pTarget);   // 0x0000000140A6B9B0

struct String_0000000140713C40
{
    const char* pData;              // 0x00
    unsigned long long nSize;       // 0x08
};

// 0x0000000140713C40
unsigned char* sub_0000000140713C40(int nField, const String_0000000140713C40* pValue, unsigned char* pTarget)
// iblis: differs the field number, the text and the output cursor; the other declaration names it by its caller's types
{
    unsigned int nTag = (nField << 3) | 2;
    if (nTag < 0x80)
    {
        *pTarget = (unsigned char)nTag;
        pTarget += 1;
    }
    else if (nTag < 0x4000)
    {
        pTarget[0] = (unsigned char)(nTag | 0x80);
        pTarget[1] = (unsigned char)(nTag >> 7);
        pTarget += 2;
    }
    else
        pTarget = sub_0000000140A6B9B0(nTag, pTarget);

    unsigned int nSize = (unsigned int)pValue->nSize;
    if (nSize < 0x80)
    {
        *pTarget = (unsigned char)nSize;
        pTarget += 1;
    }
    else
        pTarget = sub_0000000140A6B9B0(nSize, pTarget);

    long long nLength = (int)pValue->nSize;
    memcpy(pTarget, pValue->pData, nLength);
    return pTarget + nLength;
}
