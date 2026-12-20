#include <new>

struct Value_140F6C880
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08

    Value_140F6C880() : pFirst(nullptr), pSecond(nullptr) {}
    Value_140F6C880(const Value_140F6C880& tOther) : pFirst(nullptr), pSecond(nullptr) { *this = tOther; }
    Value_140F6C880& operator=(const Value_140F6C880& tOther)
    {
        pSecond = tOther.pSecond;
        pFirst = tOther.pFirst;
        return *this;
    }
};

struct Array_140816520
{
    Value_140F6C880* pData;                 // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C

    Array_140816520() : pData(nullptr), nCount(0), nCapacity(0) {}
};

bool sub_0000000140816520(Array_140816520* pVector, unsigned int nCapacity);   // 0x0000000140816520

extern unsigned int g_0000000141F718EC;   // 0x0000000141F718EC

inline bool Resize(Array_140816520* pArray, unsigned int nCount)
{
    if (nCount > pArray->nCapacity && !sub_0000000140816520(pArray, nCount))
        return false;
    int nDelta = (int)(pArray->nCount - nCount);
    if (nDelta < 0)
    {
        Value_140F6C880* p = pArray->pData + nCount + nDelta;
        for (long long i = -(long long)nDelta; i; --i, ++p)
            new (p) Value_140F6C880();
    }
    pArray->nCount = nCount;
    return true;
}

struct Table_140F6C880
{
    Array_140816520 tEntries;               // 0x00
    Value_140F6C880 tDefault;               // 0x10

    Table_140F6C880(const Value_140F6C880& tValue);
    Table_140F6C880(const Value_140F6C880& tValue, unsigned int nCount) : tEntries(), tDefault(tValue)
    {
        if (!Resize(&tEntries, nCount))
            return;
        for (unsigned int i = 0; i < tEntries.nCount; ++i)
            tEntries.pData[i] = tValue;
    }
};

// Fills a new table with one copy of the value per slot (slot count from g_141F718EC).
// 0x0000000140F6C880
Table_140F6C880::Table_140F6C880(const Value_140F6C880& tValue) : Table_140F6C880(tValue, g_0000000141F718EC)
{
}
