// Returns the first entry whose name equals the given text, or null.
struct Entry_00000001405F7C10
{
    void* pVtbl;                    // 0x00
    const char* szName;             // 0x08
};

struct Vector_00000001405F7C10
{
    Entry_00000001405F7C10** pData; // 0x00
    unsigned long long nCount;      // 0x08
};

struct Object_00000001405F7C10
{
    char _unk0x00[0x58];
    Vector_00000001405F7C10 tEntries;   // 0x58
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

// 0x00000001405F7C10
Entry_00000001405F7C10* sub_00000001405F7C10(Object_00000001405F7C10* pObject, const char* szName)
{
    // non-original: a lambda around the code; the original probably inlined a helper here
    return [&]() -> Entry_00000001405F7C10*
    {
            Entry_00000001405F7C10** ppEntry = pObject->tEntries.pData;
            Entry_00000001405F7C10** ppEnd = ppEntry + pObject->tEntries.nCount;
            for (; ppEntry != ppEnd; ++ppEntry)
            {
                struct { Entry_00000001405F7C10* p; } tEntry = { *ppEntry };
                if (IsSameName(tEntry.p->szName, szName))
                    return tEntry.p;
            }
            return nullptr;
    }();
}
