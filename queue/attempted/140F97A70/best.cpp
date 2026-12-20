struct Pair_1407EED70
{
    void* p0;   // 0x00
    void* p8;   // 0x08
};

struct Settings_1407EED70
{
    unsigned int nFlags;        // 0x00
    char pad04[0x4];
    Pair_1407EED70 tPair08;     // 0x08
    Pair_1407EED70 tPair18;     // 0x18
    Pair_1407EED70 tPair28;     // 0x28
    Pair_1407EED70 tPair38;     // 0x38
    char pad48[0x8];
    int n50;                    // 0x50
    char pad54[0x4];
    void* p58;                  // 0x58
};

// Copies every field the source sets over this one and merges its flags.
void sub_00000001407EED70(Settings_1407EED70* pThis, const Settings_1407EED70* pOther);   // 0x00000001407EED70

typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

struct Array_140816520
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};
bool sub_0000000140816520(Array_140816520* pArray, unsigned int nCount);   // 0x0000000140816520

// An entry of the settings' list: 16 bytes copied as they are.
struct Entry_140F97A70
{
    void* p0;   // 0x00
    void* p8;   // 0x08
};

// Settings with three more optional values (flags 1, 2, 4) and a list of entries.
struct Settings_140F97A70 : Settings_1407EED70
{
    char pad60[0x8];
    void* p68;                  // 0x68  flag 1
    void* p70;                  // 0x70  flag 2
    void* p78;                  // 0x78  flag 4
    Array_140816520 tEntries;   // 0x80
};

template <typename T> inline void Swap(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

// Appends tOther's entries, taking its storage first when it holds more.
inline void AppendEntries(Array_140816520* pEntries, Array_140816520* pOther)
{
    if (pEntries->nSize < pOther->nSize)
    {
        Swap(pEntries->pData, pOther->pData);
        Swap(pEntries->nSize, pOther->nSize);
        Swap(pEntries->nCapacity, pOther->nCapacity);
    }
    if (pOther->nSize)
    {
        unsigned int nNeeded = pEntries->nSize + pOther->nSize;
        if (nNeeded <= pEntries->nCapacity || sub_0000000140816520(pEntries, nNeeded))
        {
            Entry_140F97A70* pFrom = (Entry_140F97A70*)pOther->pData;
            Entry_140F97A70* pTo = (Entry_140F97A70*)pEntries->pData + pEntries->nSize;
            Entry_140F97A70* pEnd = pTo + pOther->nSize;
            for (; pTo < pEnd; ++pTo, ++pFrom)
                if (pTo)
                    *pTo = *pFrom;
            pEntries->nSize += pOther->nSize;
        }
    }
}

// Merges pOther into this: appends its entries, copies the values its flags set, then merges the base settings.
// 0x0000000140F97A70
void sub_0000000140F97A70(Settings_140F97A70* pThis, Settings_140F97A70* pOther)
{
    AppendEntries(&pThis->tEntries, &pOther->tEntries);
    if (pOther->nFlags & 4)
        pThis->p78 = pOther->p78;
    if (pOther->nFlags & 1)
        pThis->p68 = pOther->p68;
    if (pOther->nFlags & 2)
        pThis->p70 = pOther->p70;
    sub_00000001407EED70(pThis, pOther);
}
