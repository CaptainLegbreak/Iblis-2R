class String_0000000140A973B0
{
public:
    int char32At(int nOffset) const;   // 0x0000000140A481F0
    int length() const { return nLengthAndFlags >= 0 ? nLengthAndFlags >> 5 : nLength; }

    void* pVtable;
    short nLengthAndFlags;
    short nPad;
    int nLength;
};
struct Position_0000000140A973B0 { char pad0[8]; int nIndex; };
struct Iterator_0000000140A973B0
{
    const String_0000000140A973B0* pString;
    const Position_0000000140A973B0* pPosition;
    char pad10[8];
    const String_0000000140A973B0* pOverride;
    int nOverrideIndex;
};

// 0x0000000140A973B0
int sub_0000000140A973B0(const Iterator_0000000140A973B0* pIterator)
{
    if (pIterator->pOverride)
    {
        return pIterator->pOverride->char32At(pIterator->nOverrideIndex);
    }
    int nIndex = pIterator->pPosition->nIndex;
    if (nIndex < pIterator->pString->length())
    {
        return pIterator->pString->char32At(nIndex);
    }
    return -1;
}
