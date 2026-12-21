// 0x000000014007D000  removes every registry entry with the given id (std::remove_if then erase); false when the
// registry is empty.

#include <cstring>

struct Entry_083750
{
    int nId;
    int nPad;
    void* pData;
};

struct Settings_077F30
{
    char pad0[0x80];
    Entry_083750* pEntries;         // 0x80
    unsigned long long nCount;      // 0x88
};

extern Settings_077F30* g_0000000141E11688;   // 0x0000000141E11688

// 0x000000014007D000
bool sub_000000014007D000(int nId)
{
    Settings_077F30* pRegistry = g_0000000141E11688;
    if (pRegistry->nCount <= 0)
        return false;
    Entry_083750* pEnd = &pRegistry->pEntries[pRegistry->nCount];
    Entry_083750* pFirst = &pRegistry->pEntries[0];
    for (; pFirst != pEnd; ++pFirst)
    {
        if (pFirst->nId == nId)
            break;
    }
    if (pFirst != pEnd)
    {
        for (Entry_083750* pNext = pFirst + 1; pNext != pEnd; ++pNext)
        {
            if (pNext->nId != nId)
                *pFirst++ = *pNext;
        }
    }
    if (pFirst != pEnd)
    {
        Entry_083750* pOldEnd = pRegistry->pEntries + pRegistry->nCount;
        unsigned long long nTail = pOldEnd - pEnd;
        memcpy(pFirst, pEnd, nTail * sizeof(Entry_083750));
        pRegistry->nCount = pFirst + nTail - pRegistry->pEntries;
    }
    return true;
}
