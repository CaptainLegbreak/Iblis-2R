extern "C" int __cdecl memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);

struct StringData_1407E6080
{
    void* pVtbl;                // 0x00
    long volatile nRefs;        // 0x08
    int nUnknown0C;             // 0x0C
    int nLength;                // 0x10: length in the low 30 bits, a negative value keeps the text on the heap
    char unk0x14[0x0C];
    union
    {
        char* pHeap;            // 0x20
        char aInline[8];        // 0x20
    };

    char* GetText()
    {
        return nLength >= 0 ? aInline : pHeap;
    }
};

struct String_1407E6080
{
    StringData_1407E6080* pData;

    char* GetText()
    {
        return pData ? pData->GetText() : nullptr;
    }
    bool IsEmpty()
    {
        char* szText = GetText();
        return !szText || !*szText;
    }
};

struct StringView_1407E6080
{
    const char* pText;          // 0x00
    unsigned int nLength;       // 0x08
};

// 0x00000001407E6080
bool sub_00000001407E6080(String_1407E6080* pString, const StringView_1407E6080* pView)
{
    unsigned int nLength = pView->nLength;
    if (nLength && !pString->IsEmpty())
    {
        if ((pString->pData->nLength & 0x3FFFFFFF) != nLength)
            return false;
        if (memcmp(pString->GetText(), pView->pText, nLength) != 0)
            return false;
        return true;
    }
    bool bEmpty = pString->IsEmpty();
    bool bViewEmpty = nLength == 0;
    return bEmpty == bViewEmpty;
}
