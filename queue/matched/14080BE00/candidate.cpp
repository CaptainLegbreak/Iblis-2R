// iblis: std:c++17
// iblis: fp:fast
struct Writer_140817440;
void sub_0000000140817440(const char* pText, Writer_140817440* pWriter);   // 0x0000000140817440

// An index into an array; a search that finds nothing returns the shared invalid one.
struct Index_14080BE00
{
    unsigned int nValue;
};
extern int g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the invalid index is an index object, not a plain int

struct Key_14080BE00
{
    float aValues[2];

    __forceinline bool operator==(const Key_14080BE00& tOther) const
    {
        for (unsigned int i = 0; i < 2; ++i)
            if (aValues[i] != tOther.aValues[i])
                return false;
        return true;
    }
};

struct Row_14080BE00
{
    const char* pName;                      // 0x00
    Key_14080BE00 tKey;                     // 0x08
};

struct Rows_14080BE00
{
    Row_14080BE00* pRows;                   // 0x00
    unsigned int nRows;                     // 0x08

    __forceinline const Row_14080BE00& operator[](unsigned int nIndex) const { return pRows[nIndex]; }
};

struct Self_14080BE00
{
    void* p00;                              // 0x00
    Writer_140817440* pWriter;              // 0x08
};

__forceinline Index_14080BE00 Find_14080BE00(const Rows_14080BE00& tRows, const Key_14080BE00& tKey)
{
    for (unsigned int i = 0; i < tRows.nRows; ++i)
        if (tRows[i].tKey == tKey)
            return Index_14080BE00{i};
    return (*(Index_14080BE00*)&g_0000000141D38140);
}

// Finds the row with this key; when there is one, hands its name to the writer.
// 0x000000014080BE00
bool sub_000000014080BE00(Self_14080BE00* pSelf, const Key_14080BE00& tKey, const Rows_14080BE00& tRows)
{
    Index_14080BE00 tIndex = Find_14080BE00(tRows, tKey);
    if (tIndex.nValue == (*(Index_14080BE00*)&g_0000000141D38140).nValue)
        return false;
    sub_0000000140817440(tRows.pRows[tIndex.nValue].pName, pSelf->pWriter);
    return true;
}
