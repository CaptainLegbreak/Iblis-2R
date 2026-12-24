// 0x00000001406989F0: looks the name up in the global hash table and, when found, writes the entry's byte at
// 0x18 to the output; the output is left alone otherwise.

extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)

struct Key_1406989F0
{
    const char* pName;                      // 0x00
    unsigned long long nLength;             // 0x08
};

struct Node_1406989F0
{
    char aUnk00[0x18];
    unsigned char nValue;                   // 0x18
};

unsigned long long sub_000000014005F960(const char* pName);   // 0x000000014005F960
Node_1406989F0** sub_0000000140077380(unsigned long long nMask, Node_1406989F0** ppBucket, Key_1406989F0* pKey);   // 0x0000000140077380
extern Node_1406989F0** g_0000000141AD0BD8;   // 0x0000000141AD0BD8
extern unsigned long long g_0000000141AD0BD0;   // 0x0000000141AD0BD0

// 0x00000001406989F0
void sub_00000001406989F0(unsigned char* pOut, const char* pName)
{
    Key_1406989F0 tKey;
    tKey.pName = pName;
    unsigned long long nLength = 0;
    if (*pName)
        nLength = strlen(pName);
    tKey.nLength = nLength;
    Node_1406989F0** ppBuckets = g_0000000141AD0BD8;
    if (ppBuckets)
    {
        unsigned long long nHash = sub_000000014005F960(pName);
        unsigned long long nMask = g_0000000141AD0BD0 - 1;
        Node_1406989F0** ppNode = sub_0000000140077380(nMask, &ppBuckets[nHash & nMask], &tKey);
        if (*ppNode)
            *pOut = (*ppNode)->nValue;
    }
}
