// iblis: std:c++17
// iblis: fp:fast
struct Writer_140817440;
void sub_0000000140817440(const char* pText, Writer_140817440* pWriter);   // 0x0000000140817440

// An index into an array; a search that finds nothing returns the shared invalid one.
struct Index_14080BD70
{
    unsigned int nValue;
};
extern int g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the invalid index is an index object, not a plain int

struct Key_14080BD70
{
    float aValues[1];

    __forceinline bool operator==(const Key_14080BD70& tOther) const
    {
        for (unsigned int i = 0; i < 1; ++i)
            if (aValues[i] != tOther.aValues[i])
                return false;
        return true;
    }
};

struct Row_14080BD70
{
    const char* pName;                      // 0x00
    Key_14080BD70 tKey;                     // 0x08
};

struct Rows_14080BD70
{
    Row_14080BD70* pRows;                   // 0x00
    unsigned int nRows;                     // 0x08

    __forceinline const Row_14080BD70& operator[](unsigned int nIndex) const { return pRows[nIndex]; }
};

struct Self_14080BD70
{
    void* p00;                              // 0x00
    Writer_140817440* pWriter;              // 0x08
};

__forceinline Index_14080BD70 Find_14080BD70(const Rows_14080BD70& tRows, const Key_14080BD70& tKey)
{
    for (unsigned int i = 0; i < tRows.nRows; ++i)
        if (tRows[i].tKey == tKey)
            return Index_14080BD70{i};
    return (*(Index_14080BD70*)&g_0000000141D38140);
}

// Finds the row with this key; when there is one, hands its name to the writer.
// 0x000000014080BD70
bool sub_000000014080BD70(Self_14080BD70* pSelf, const Key_14080BD70& tKey, const Rows_14080BD70& tRows)
{
    Index_14080BD70 tIndex = Find_14080BD70(tRows, tKey);
    if (tIndex.nValue == (*(Index_14080BD70*)&g_0000000141D38140).nValue)
        return false;
    sub_0000000140817440(tRows.pRows[tIndex.nValue].pName, pSelf->pWriter);
    return true;
}
