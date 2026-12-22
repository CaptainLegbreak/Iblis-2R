// Returns the first entry whose name equals the given text, or null.
struct Entry_0000000140667550
{
    void* pVtbl;                    // 0x00
    const char* szName;             // 0x08
};

struct Vector_0000000140667550
{
    Entry_0000000140667550** pData; // 0x00
    unsigned long long nCount;      // 0x08
};

struct Object_0000000140667550
{
    char _unk0x00[0x58];
    Vector_0000000140667550 tEntries;   // 0x58
};

inline bool IsSameName(const char* szLeft, const char* szRight)
{
    int nLeft = (unsigned char)*szLeft++;
    unsigned char cRight = (unsigned char)*szRight++;
    int nRight = cRight;
    while (nLeft)
    {
        if (nLeft != nRight)
            return false;
        char cLeft = *szLeft++;
        nLeft = (unsigned char)cLeft;
        nRight = (unsigned char)*szRight++;
    }
    return nLeft == nRight;
}

// 0x0000000140667550
Entry_0000000140667550* sub_0000000140667550(Object_0000000140667550* pObject, const char* szName)
{
    // non-original: a lambda around the code; the original probably inlined a helper here
    return [&]() -> Entry_0000000140667550*
    {
            Entry_0000000140667550** ppEntry = pObject->tEntries.pData;
            Entry_0000000140667550** ppEnd = ppEntry + pObject->tEntries.nCount;
            for (; ppEntry != ppEnd; ++ppEntry)
            {
                struct { Entry_0000000140667550* p; } tEntry = { *ppEntry };
                if (IsSameName(tEntry.p->szName, szName))
                    return tEntry.p;
            }
            return nullptr;
    }();
}
