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

// Two small arrays of 16-byte entries are equal: the same count, and each pair of entries with the same kind
// and equal by 0x1407FCAD0.
struct Entry_1407FD2C0
{
    Text_1407FCAD0 tName;                   // 0x00
    int nKind;                              // 0x08
    unsigned int nPad;                      // 0x0C
};

// A growable array that keeps its first element inside itself.
__forceinline bool SameKind(const int& a, const int& b) { return a == b; }
__forceinline bool SameKindV(int a, int b) { return a == b; }
__forceinline bool SameName(const Text_1407FCAD0& a, const Text_1407FCAD0& b) { return sub_00000001407FCAD0(a, b); }
__forceinline bool SameNameR(const Text_1407FCAD0& b, const Text_1407FCAD0& a) { return sub_00000001407FCAD0(a, b); }
__forceinline bool SameNameP(const Text_1407FCAD0* a, const Text_1407FCAD0* b) { return sub_00000001407FCAD0(*a, *b); }
struct SmallArray_1407FD2C0
{
    unsigned int nCountAndFlag;             // 0x00: the top bit is set while the elements are on the heap
    union
    {
        Entry_1407FD2C0* pElements;         // 0x08
        unsigned char aInline[1 * sizeof(Entry_1407FD2C0) + 7];
    };

    __forceinline const Entry_1407FD2C0* Elements() const
    {
        return (nCountAndFlag & 0x80000000) ? pElements
                                            : (const Entry_1407FD2C0*)(((unsigned long long)aInline + 7) & ~7ull);
    }
    __forceinline const Entry_1407FD2C0& At(unsigned int n) const { return Elements()[n]; }
    const Entry_1407FD2C0& operator[](unsigned int n) const { return Elements()[n]; }
    __forceinline bool IsHeap() const { return (nCountAndFlag & 0x80000000) != 0; }
    __forceinline unsigned int Count() const { return nCountAndFlag & 0x7FFFFFFF; }
};

// 0x00000001407FD2C0
bool sub_00000001407FD2C0(const SmallArray_1407FD2C0* pLeft, const SmallArray_1407FD2C0* pRight)
{
    unsigned int nL = pLeft->Count();
    unsigned int nR = pRight->Count();
    if (nR != nL)
        return false;
    for (unsigned int i = 0; i < pRight->Count(); ++i)
    {
        if (!SameKind(pLeft->Elements()[i].nKind, pRight->Elements()[i].nKind))
            return false;
        const Text_1407FCAD0& tL = pLeft->Elements()[i].tName;
        const Text_1407FCAD0& tR = pRight->Elements()[i].tName;
        if (!sub_00000001407FCAD0(tL, tR))
            return false;
    }
    return true;
}
