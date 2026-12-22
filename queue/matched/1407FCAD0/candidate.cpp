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

bool sub_00000001407FC7D0(const wchar_t* pFirst, const wchar_t* pSecond);   // 0x00000001407FC7D0

// Tells whether two shared wide strings hold the same text; a missing one equals an empty one.
// 0x00000001407FCAD0
bool sub_00000001407FCAD0(const Text_1407FCAD0& tA, const Text_1407FCAD0& tB)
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
