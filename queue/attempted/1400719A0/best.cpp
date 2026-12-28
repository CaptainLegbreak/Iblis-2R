// Takes every entry with this id out of the settings' list; false when the list is empty.
#include <cstring>
struct Settings_077F30;
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448

struct Entry_1400719A0
{
    int nId;                                // 0x00
    int aData[4];                           // 0x04
};
struct List_1400719A0
{
    Entry_1400719A0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08

    bool IsValid(unsigned int n) const { return (unsigned long long)n < nSize; }
    bool Any() const { return nSize > 0; }
    Entry_1400719A0* begin() { return pData; }
    Entry_1400719A0* end() { return pData + nSize; }
    void Erase(Entry_1400719A0* pFirst, Entry_1400719A0* pLast)
    {
        if (pFirst == pLast)
            return;
        const long long nBytes = reinterpret_cast<char*>(end()) - reinterpret_cast<char*>(pLast);
        const long long nMoved = nBytes / (long long)sizeof(Entry_1400719A0);
        memmove(pFirst, pLast, nMoved * sizeof(Entry_1400719A0));
        nSize = (pFirst + nMoved) - pData;
    }
};
struct Settings_1400719A0
{
    char pad00[0x80];
    List_1400719A0 tList;                   // 0x80
};

// Moves the entries that stay to the front and returns the new end.
inline Entry_1400719A0* RemoveId(Entry_1400719A0* p, Entry_1400719A0* const pEnd, const int nId)
{
    for (; p != pEnd; ++p)
    {
        if (p->nId == nId)
            break;
    }
    if (p == pEnd)
        return p;
    for (Entry_1400719A0* pNext = p + 1; pNext != pEnd; ++pNext)
    {
        if (pNext->nId != nId)
            *p++ = *pNext;
    }
    return p;
}

inline unsigned long long Count() { return reinterpret_cast<Settings_1400719A0*>(g_0000000141D22448)->tList.nSize; }
inline Settings_1400719A0* GetSettings() { return reinterpret_cast<Settings_1400719A0*>(g_0000000141D22448); }
inline List_1400719A0& GetList() { return GetSettings()->tList; }
inline bool AnyEntries() { return GetList().nSize > 0; }
// 0x00000001400719A0
bool sub_00000001400719A0(int nId)
{
    Settings_1400719A0* const pSettings = GetSettings(); List_1400719A0& tList = pSettings->tList;
    if (AnyEntries() == false)
        return false;
    Entry_1400719A0* const pEnd = tList.end();
    tList.Erase(RemoveId(tList.begin(), pEnd, nId), pEnd);
    return true;
}
