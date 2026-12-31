union Token
{
    void* pointer;
    int integer;
};

struct Element
{
    int nHash;                      // 0x00
    Token value;                    // 0x08
    Token key;                      // 0x10
};

typedef signed char (*Comparator)(const Token a, const Token b);

struct HashTable
{
    Element* pElements;             // 0x00
    void* pKeyHasher;
    Comparator pKeyComparator;      // 0x10
    void* pValueComparator;
    void* pKeyDeleter;              // 0x20
    void* pValueDeleter;            // 0x28
    int nCount;                     // 0x30
    int nLength;                    // 0x34
};

static const int kDeleted = (int)0x80000000;
static const int kEmpty = kDeleted + 1;

// Finds the element holding the key, or the one a new key with this hash should use, by double hashing.
// 0x00000001413A5F70
Element* sub_00000001413A5F70(const HashTable* pTable, Token key, int nHash)
{
    int nFirstDeleted = -1;
    int nIndex, nStart;
    int nJump = 0;
    int nTableHash;
    Element* pElements = pTable->pElements;

    nHash &= 0x7FFFFFFF;
    nStart = nIndex = (nHash ^ 0x4000000) % pTable->nLength;
    do
    {
        nTableHash = pElements[nIndex].nHash;
        if (nTableHash == nHash)
        {
            if ((*pTable->pKeyComparator)(key, pElements[nIndex].key))
                return &(pElements[nIndex]);
        }
        else if (!(nTableHash < 0))
        {
        }
        else if (nTableHash == kEmpty)
        {
            break;
        }
        else if (nFirstDeleted < 0)
        {
            nFirstDeleted = nIndex;
        }
        if (nJump == 0)
            nJump = (nHash % (pTable->nLength - 1)) + 1;
        nIndex = (nIndex + nJump) % pTable->nLength;
    } while (nIndex != nStart);

    if (nFirstDeleted >= 0)
        nIndex = nFirstDeleted;
    else if (nTableHash != kEmpty)
        return nullptr;
    return &(pElements[nIndex]);
}
