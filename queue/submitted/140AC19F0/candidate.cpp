// iblis: std:c++17
// Finds the entry of a table that goes by a name, or the last enabled one when no name is given and all share one name.
struct Entry_140AC19F0
{
    const char* szName;                     // 0x00
    char _unk0x08[0x8];
    bool bEnabled;                          // 0x10
    char _unk0x11[0x9F];

    const char* GetName() const { return szName ? szName : ""; }
};

struct Table_140AC19F0
{
    char _unk0x00[0x20];
    Entry_140AC19F0* pEntries;              // 0x20
    unsigned int nCount;                    // 0x28
};

static inline bool IsNullOrEmpty(const char* sz)
{
    return !sz || !*sz;
}

static inline int CompareStrings(const char* szLeft, const char* szRight)
{
    for (;;)
    {
        const int nLeft = (unsigned char)*szLeft++;
        const int nRight = (unsigned char)*szRight++;
        if (!nLeft || nLeft != nRight)
            return nLeft - nRight;
    }
}

static inline bool AreEqual(const char* szLeft, const char* szRight)
{
    return CompareStrings(szLeft, szRight) == 0;
}

// 0x0000000140AC19F0
const Entry_140AC19F0* sub_0000000140AC19F0(const Table_140AC19F0* pThis, const char* szName)
{
    if (pThis->nCount == 0)
        return nullptr;
    const Entry_140AC19F0* pFound = nullptr;
    if (IsNullOrEmpty(szName))
    {
        const char* szFirst = pThis->pEntries[0].GetName();
        for (unsigned int i = 0; i < pThis->nCount; ++i)
        {
            const Entry_140AC19F0* pEntry = &pThis->pEntries[i];
            if (!AreEqual(pEntry->GetName(), szFirst))
                return nullptr;
            if (pEntry->bEnabled)
                pFound = pEntry;
        }
    }
    else
    {
        for (unsigned int i = 0; i < pThis->nCount; ++i)
        {
            const Entry_140AC19F0* pEntry = &pThis->pEntries[i];
            const char* szEntry = pEntry->GetName();
            if (pEntry->bEnabled && AreEqual(szEntry, szName))
            {
                pFound = pEntry;
                break;
            }
        }
    }
    return pFound;
}
