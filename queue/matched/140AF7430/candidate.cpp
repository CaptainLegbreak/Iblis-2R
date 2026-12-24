
#include <cstring>

struct Key_0000000140AF7430
{
    unsigned char aHigh[5];                 // 0x00
    unsigned char aLow[4];                  // 0x05
};

// Orders two keys: ascending by the 5-byte part, then descending by the 4-byte part.
// 0x0000000140AF7430
bool sub_0000000140AF7430(const Key_0000000140AF7430* pLeft, const Key_0000000140AF7430* pRight)
{
    const int nHigh = memcmp(pLeft->aHigh, pRight->aHigh, sizeof(pLeft->aHigh));
    return nHigh < 0 || (nHigh <= 0 && memcmp(pRight->aLow, pLeft->aLow, sizeof(pLeft->aLow)) < 0);
}
