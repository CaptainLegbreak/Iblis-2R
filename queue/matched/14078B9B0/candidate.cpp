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

bool sub_000000014078B6B0(const wchar_t* pFirst, const wchar_t* pSecond);   // 0x000000014078B6B0

// Tells whether two shared wide strings hold the same text; a missing one equals an empty one.
// 0x000000014078B9B0
bool sub_000000014078B9B0(const Text_14078B9B0& tA, const Text_14078B9B0& tB)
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
