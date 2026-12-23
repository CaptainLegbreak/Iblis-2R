// iblis: std:c++17
// A shared wide string's block: the length and flags, then the text in place, or a pointer to it when the top flag is set.
struct TextBlock_1407FCAD0
{
    unsigned char aHeader[16];                // 0x00
    unsigned int nFlags;                      // 0x10, length in the low 30 bits
    unsigned int pad14;
    const wchar_t* pExternal;                 // 0x18
    wchar_t aStorage[8];                      // 0x20

    int GetLength() const { return nFlags & 0x3FFFFFFF; }
    const wchar_t* GetData() const
    {
        if ((int)nFlags >= 0)
            return aStorage;
        return pExternal;
    }
};

struct Text_1407FCAD0
{
    const TextBlock_1407FCAD0* pBlock;

    const wchar_t* GetText() const { return pBlock->GetData(); }
};

// Tells whether two wide texts are the same; a null one equals an empty one.
// 0x00000001407FC7D0
static __declspec(noinline) bool sub_00000001407FC7D0(const wchar_t* pFirst, const wchar_t* pSecond)
{
    const bool bFirstEmpty = !pFirst || !pFirst[0];
    const bool bSecondEmpty = !pSecond || !pSecond[0];
    if (bFirstEmpty || bSecondEmpty)
        return bFirstEmpty == bSecondEmpty;
    unsigned int i = 0;
    while (pFirst[i] && pSecond[i])
    {
        if (pFirst[i] != pSecond[i])
            return false;
        ++i;
    }
    return pFirst[i] == pSecond[i];
}

// Tells whether two shared wide strings hold the same text; a missing one equals an empty one.
// 0x00000001407FCAD0
static __declspec(noinline) bool sub_00000001407FCAD0(const Text_1407FCAD0& tA, const Text_1407FCAD0& tB)
{
    const TextBlock_1407FCAD0* pA = tA.pBlock;
    const TextBlock_1407FCAD0* pB = tB.pBlock;
    if ((bool)((pA != nullptr) & (pB != nullptr)))
    {
        if (pA->GetLength() != pB->GetLength())
            return false;
        if (tA.GetText() == tB.GetText())
            return true;
        return sub_00000001407FC7D0(tA.GetText(), tB.GetText());
    }
    if (pA != nullptr)
        return *pA->GetData() == 0;
    if (pB != nullptr)
        return *pB->GetData() == 0;
    return true;
}

struct Writer_140817440;
void sub_0000000140817440(const char* pText, Writer_140817440* pWriter);   // 0x0000000140817440

// An index into an array; a search that finds nothing returns the shared invalid one.
struct Index_14080B6D0
{
    unsigned int nValue;
};
extern int g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the invalid index is an index object, not a plain int

struct Row_14080B6D0
{
    const char* pName;                      // 0x00
    Text_1407FCAD0 tKey;                    // 0x08
};

struct Rows_14080B6D0
{
    Row_14080B6D0* pRows;                   // 0x00
    unsigned int nRows;                     // 0x08

    __forceinline const Text_1407FCAD0& Key(unsigned int nIndex) const { return pRows[nIndex].tKey; }
};

struct Self_14080B6D0
{
    void* p00;                              // 0x00
    Writer_140817440* pWriter;              // 0x08
};

__forceinline Index_14080B6D0 Find_14080B6D0(const Rows_14080B6D0& tRows, const Text_1407FCAD0& tKey)
{
    for (unsigned int i = 0; i < tRows.nRows; ++i)
        if (sub_00000001407FCAD0(tRows.Key(i), tKey))
            return Index_14080B6D0{i};
    return (*(Index_14080B6D0*)&g_0000000141D38140);
}

// Finds the row with this key; when there is one, hands its name to the writer.
// 0x000000014080B6D0
bool sub_000000014080B6D0(Self_14080B6D0* pSelf, const Text_1407FCAD0& tKey, const Rows_14080B6D0& tRows)
{
    Index_14080B6D0 tIndex = Find_14080B6D0(tRows, tKey);
    if (tIndex.nValue == (*(Index_14080B6D0*)&g_0000000141D38140).nValue)
        return false;
    sub_0000000140817440(tRows.pRows[tIndex.nValue].pName, pSelf->pWriter);
    return true;
}
