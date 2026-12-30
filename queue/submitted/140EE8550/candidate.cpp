#include <new>

struct Value_140EE8550
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08

    Value_140EE8550() : pFirst(nullptr), pSecond(nullptr) {}
    Value_140EE8550(const Value_140EE8550& tOther) : pFirst(nullptr), pSecond(nullptr) { *this = tOther; }
    Value_140EE8550& operator=(const Value_140EE8550& tOther)
    {
        pSecond = tOther.pSecond;
        pFirst = tOther.pFirst;
        return *this;
    }
};

struct Array_1407A5400
{
    Value_140EE8550* pData;                 // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C

    Array_1407A5400() : pData(nullptr), nCount(0), nCapacity(0) {}
};

bool sub_00000001407A5400(Array_1407A5400* pVector, unsigned int nCapacity);   // 0x00000001407A5400

extern unsigned int g_0000000141E8269C;   // 0x0000000141E8269C

inline bool Resize(Array_1407A5400* pArray, unsigned int nCount)
{
    const unsigned int nOld = pArray->nCount;
    if (nCount > pArray->nCapacity && !sub_00000001407A5400(pArray, nCount))
        return false;
    const int nDelta = (int)(nOld - nCount);
    Value_140EE8550* pEnd = pArray->pData + nCount;
    if (nCount > nOld)
    {
        for (long long i = nDelta; i < 0; ++i)
        {
            Value_140EE8550* p = &pEnd[i];
            if (p)
                new (p) Value_140EE8550();
        }
    }
    pArray->nCount = nCount;
    return true;
}

struct Table_140EE8550
{
    Array_1407A5400 tEntries;               // 0x00
    Value_140EE8550 tDefault;               // 0x10

    Table_140EE8550(const Value_140EE8550& tValue);
    Table_140EE8550(const Value_140EE8550& tValue, unsigned int nCount) : tEntries(), tDefault(tValue)
    {
        if (!Resize(&tEntries, nCount))
            return;
        for (unsigned int i = 0; i < tEntries.nCount; ++i)
            tEntries.pData[i] = tValue;
    }
};

// Fills a new table with one copy of the value per slot (slot count from g_141E8269C).
// 0x0000000140EE8550
Table_140EE8550::Table_140EE8550(const Value_140EE8550& tValue) : Table_140EE8550(tValue, g_0000000141E8269C)
{
}
