// iblis: std:c++17
// A shared wide string's block: the length and flags, then the text in place, or a pointer to it when the top flag is set.
struct TextBlock_14078B9B0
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

struct Text_14078B9B0
{
    const TextBlock_14078B9B0* pBlock;

    const wchar_t* GetText() const { return pBlock->GetData(); }
};

// Tells whether two wide texts are the same; a null one equals an empty one.
// 0x000000014078B6B0
static __declspec(noinline) bool sub_000000014078B6B0(const wchar_t* pFirst, const wchar_t* pSecond)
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
// 0x000000014078B9B0
static __declspec(noinline) bool sub_000000014078B9B0(const Text_14078B9B0& tA, const Text_14078B9B0& tB)
{
    const TextBlock_14078B9B0* pA = tA.pBlock;
    const TextBlock_14078B9B0* pB = tB.pBlock;
    if ((bool)((pA != nullptr) & (pB != nullptr)))
    {
        if (pA->GetLength() != pB->GetLength())
            return false;
        if (tA.GetText() == tB.GetText())
            return true;
        return sub_000000014078B6B0(tA.GetText(), tB.GetText());
    }
    if (pA != nullptr)
        return *pA->GetData() == 0;
    if (pB != nullptr)
        return *pB->GetData() == 0;
    return true;
}

struct Writer_1407A6320;
void sub_00000001407A6320(const char* pText, Writer_1407A6320* pWriter);   // 0x00000001407A6320

// An index into an array; a search that finds nothing returns the shared invalid one.
struct Index_14079A5B0
{
    unsigned int nValue;
};
extern int g_0000000141C48F60;   // 0x0000000141C48F60

struct Row_14079A5B0
{
    const char* pName;                      // 0x00
    Text_14078B9B0 tKey;                    // 0x08
};

struct Rows_14079A5B0
{
    Row_14079A5B0* pRows;                   // 0x00
    unsigned int nRows;                     // 0x08

    __forceinline const Text_14078B9B0& Key(unsigned int nIndex) const { return pRows[nIndex].tKey; }
};

struct Self_14079A5B0
{
    void* p00;                              // 0x00
    Writer_1407A6320* pWriter;              // 0x08
};

__forceinline Index_14079A5B0 Find_14079A5B0(const Rows_14079A5B0& tRows, const Text_14078B9B0& tKey)
{
    for (unsigned int i = 0; i < tRows.nRows; ++i)
        if (sub_000000014078B9B0(tRows.Key(i), tKey))
            return Index_14079A5B0{i};
    return (*(Index_14079A5B0*)&g_0000000141C48F60);
}

// Finds the row with this key; when there is one, hands its name to the writer.
// 0x000000014079A5B0
bool sub_000000014079A5B0(Self_14079A5B0* pSelf, const Text_14078B9B0& tKey, const Rows_14079A5B0& tRows)
{
    Index_14079A5B0 tIndex = Find_14079A5B0(tRows, tKey);
    if (tIndex.nValue == (*(Index_14079A5B0*)&g_0000000141C48F60).nValue)
        return false;
    sub_00000001407A6320(tRows.pRows[tIndex.nValue].pName, pSelf->pWriter);
    return true;
}
