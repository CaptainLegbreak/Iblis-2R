struct Key_140F53F60;
bool sub_00000001407E5650(const Key_140F53F60* pLeft, const Key_140F53F60* pRight);   // 0x00000001407E5650

struct Pair_140F53F60
{
    int nFirst;                             // 0x00
    int nSecond;                            // 0x04
    int nThird;                             // 0x08 (not compared)
};

struct Record_140F53F60
{
    int nType;                              // 0x00
    char pad04[0x08 - 0x04];
    char tKey[0x10 - 0x08];                 // 0x08
    float fValue;                           // 0x10
    char pad14[0x20 - 0x14];
    Pair_140F53F60* pPairs;                 // 0x20
    unsigned int nPairs;                    // 0x28
};

// Compares two records: type, key, value and every pair (first two fields).
// 0x0000000140F53F60
bool sub_0000000140F53F60(const Record_140F53F60* pLeft, const Record_140F53F60* pRight)
{
    if (pRight->nType != pLeft->nType)
        return false;
    if (!sub_00000001407E5650((const Key_140F53F60*)pLeft->tKey, (const Key_140F53F60*)pRight->tKey))
        return false;
    if (pRight->fValue != pLeft->fValue)
        return false;
    if (pLeft->nPairs != pRight->nPairs)
        return false;
    for (unsigned int i = 0; i < pLeft->nPairs; ++i)
    {
        if (pRight->pPairs[i].nFirst != pLeft->pPairs[i].nFirst)
            return false;
        if (pLeft->pPairs[i].nSecond != pRight->pPairs[i].nSecond)
            return false;
    }
    return true;
}
