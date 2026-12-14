// 0x0000000140708640: looks the name up in the global hash table and, when found, writes the entry's byte at
// 0x18 to the output; the output is left alone otherwise.

extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)

struct Key_140708640
{
    const char* pName;                      // 0x00
    unsigned long long nLength;             // 0x08
};

struct Node_140708640
{
    char aUnk00[0x18];
    unsigned char nValue;                   // 0x18
};

unsigned long long sub_0000000140064860(const char* pName);   // 0x0000000140064860
Node_140708640** sub_0000000140086090(unsigned long long nMask, Node_140708640** ppBucket, Key_140708640* pKey);   // 0x0000000140086090
extern Node_140708640** g_0000000141BBFDC0;   // 0x0000000141BBFDC0
extern unsigned long long g_0000000141BBFDB8;   // 0x0000000141BBFDB8

// 0x0000000140708640
void sub_0000000140708640(unsigned char* pOut, const char* pName)
{
    Key_140708640 tKey;
    tKey.pName = pName;
    unsigned long long nLength = 0;
    if (*pName)
        nLength = strlen(pName);
    tKey.nLength = nLength;
    Node_140708640** ppBuckets = g_0000000141BBFDC0;
    if (ppBuckets)
    {
        unsigned long long nHash = sub_0000000140064860(pName);
        unsigned long long nMask = g_0000000141BBFDB8 - 1;
        Node_140708640** ppNode = sub_0000000140086090(nMask, &ppBuckets[nHash & nMask], &tKey);
        if (*ppNode)
            *pOut = (*ppNode)->nValue;
    }
}
