// iblis: std:c++17
// iblis: fp:fast
struct Writer_1407A6320;
void sub_00000001407A6320(const char* pText, Writer_1407A6320* pWriter);   // 0x00000001407A6320

// An index into an array; a search that finds nothing returns the shared invalid one.
struct Index_14079ACE0
{
    unsigned int nValue;
};
extern int g_0000000141C48F60;   // 0x0000000141C48F60

struct Key_14079ACE0
{
    float aValues[2];

    __forceinline bool operator==(const Key_14079ACE0& tOther) const
    {
        for (unsigned int i = 0; i < 2; ++i)
            if (aValues[i] != tOther.aValues[i])
                return false;
        return true;
    }
};

struct Row_14079ACE0
{
    const char* pName;                      // 0x00
    Key_14079ACE0 tKey;                     // 0x08
};

struct Rows_14079ACE0
{
    Row_14079ACE0* pRows;                   // 0x00
    unsigned int nRows;                     // 0x08

    __forceinline const Row_14079ACE0& operator[](unsigned int nIndex) const { return pRows[nIndex]; }
};

struct Self_14079ACE0
{
    void* p00;                              // 0x00
    Writer_1407A6320* pWriter;              // 0x08
};

__forceinline Index_14079ACE0 Find_14079ACE0(const Rows_14079ACE0& tRows, const Key_14079ACE0& tKey)
{
    for (unsigned int i = 0; i < tRows.nRows; ++i)
        if (tRows[i].tKey == tKey)
            return Index_14079ACE0{i};
    return (*(Index_14079ACE0*)&g_0000000141C48F60);
}

// Finds the row with this key; when there is one, hands its name to the writer.
// 0x000000014079ACE0
bool sub_000000014079ACE0(Self_14079ACE0* pSelf, const Key_14079ACE0& tKey, const Rows_14079ACE0& tRows)
{
    Index_14079ACE0 tIndex = Find_14079ACE0(tRows, tKey);
    if (tIndex.nValue == (*(Index_14079ACE0*)&g_0000000141C48F60).nValue)
        return false;
    sub_00000001407A6320(tRows.pRows[tIndex.nValue].pName, pSelf->pWriter);
    return true;
}
