// iblis: std:c++17
struct Writer_1407A6320;
void sub_00000001407A6320(const char* pText, Writer_1407A6320* pWriter);   // 0x00000001407A6320

// An index into an array; a search that finds nothing returns the shared invalid one.
struct Index_14079A990
{
    unsigned int nValue;
};
extern int g_0000000141C48F60;   // 0x0000000141C48F60

struct Key_14079A990
{
    unsigned int aValues[1];

    __forceinline bool operator==(const Key_14079A990& tOther) const
    {
        for (unsigned int i = 0; i < 1; ++i)
            if (aValues[i] != tOther.aValues[i])
                return false;
        return true;
    }
};

struct Row_14079A990
{
    const char* pName;                      // 0x00
    Key_14079A990 tKey;                     // 0x08
};

struct Rows_14079A990
{
    Row_14079A990* pRows;                   // 0x00
    unsigned int nRows;                     // 0x08

    __forceinline const Row_14079A990& operator[](unsigned int nIndex) const { return pRows[nIndex]; }
};

struct Self_14079A990
{
    void* p00;                              // 0x00
    Writer_1407A6320* pWriter;              // 0x08
};

__forceinline Index_14079A990 Find_14079A990(const Rows_14079A990& tRows, const Key_14079A990& tKey)
{
    for (unsigned int i = 0; i < tRows.nRows; ++i)
        if (tRows[i].tKey == tKey)
            return Index_14079A990{i};
    return (*(Index_14079A990*)&g_0000000141C48F60);
}

// Finds the row with this key; when there is one, hands its name to the writer.
// 0x000000014079A990
bool sub_000000014079A990(Self_14079A990* pSelf, const Key_14079A990& tKey, const Rows_14079A990& tRows)
{
    Index_14079A990 tIndex = Find_14079A990(tRows, tKey);
    if (tIndex.nValue == (*(Index_14079A990*)&g_0000000141C48F60).nValue)
        return false;
    sub_00000001407A6320(tRows.pRows[tIndex.nValue].pName, pSelf->pWriter);
    return true;
}
