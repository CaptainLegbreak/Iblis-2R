struct UI
{
    char pad0[0xB9];
    bool bEnabled;   // 0xB9
};

extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern float g_0000000141DEF328;   // 0x0000000141DEF328

struct Entry_1405EA910
{
    char aData[0x2E8];
};

// The entry handed back for an index that is out of range.
extern char g_0000000141998DA0[];   // 0x0000000141998DA0

void* sub_00000001405EE970();   // 0x00000001405EE970

// A fixed ring of entries: nHead is the oldest slot, nTail one past the newest.
template <unsigned long long N>
struct Ring_1405EA910
{
    unsigned long long nHead;
    unsigned long long nTail;
    Entry_1405EA910 aEntries[N];

    unsigned long long Size() const
    {
        return (nTail < nHead ? nTail + N : nTail) - nHead;
    }

    Entry_1405EA910* At(unsigned long long nIndex)
    {
        return &aEntries[(nHead + nIndex) % N];
    }
};

struct Map_1405EA910
{
    unsigned long long* pData;
    unsigned long long nCount;
};

struct Object_1405EA910
{
    char pad0[0x200];
    int nMode;   // 0x200
};

inline char* Registry_1405EA910()
{
    return (char*)sub_00000001405EE970();
}

inline bool IsEnabled_1405EA910()
{
    bool bEnabled;
    if (g_0000000141E076A8)
        bEnabled = g_0000000141E076A8->bEnabled;
    else
        bEnabled = g_0000000141DEF328 > 0.0f;
    return bEnabled;
}

template <unsigned long long N>
__forceinline Entry_1405EA910* Get_1405EA910(Ring_1405EA910<N>* pRing, int nIndex)
{
    if (nIndex >= 0 && (unsigned long long)nIndex < pRing->Size())
        return pRing->At(nIndex);
    return (Entry_1405EA910*)g_0000000141998DA0;
}

// Returns the entry at an index in the ring the object's mode selects, or the empty entry.
// 0x00000001405EA910
Entry_1405EA910* sub_00000001405EA910(Object_1405EA910* pThis, int nIndex)
{
    if (pThis->nMode == 0)
    {
        bool bDirect = Registry_1405EA910()[0xC3AF0] != 0;
        Ring_1405EA910<0x401>* pRing = (Ring_1405EA910<0x401>*)(Registry_1405EA910() + 8);
        if (bDirect)
            return Get_1405EA910(pRing, nIndex);
        Map_1405EA910* pMap = (Map_1405EA910*)(Registry_1405EA910() + 0xBA300);
        if (nIndex >= 0 && (unsigned long long)nIndex < pMap->nCount)
        {
            unsigned long long nMapped = pMap->pData[nIndex];
            if (nMapped < pRing->Size())
                return pRing->At(nMapped);
        }
    }
    else if (pThis->nMode == 1)
    {
        Ring_1405EA910<0x13>* pRing;
        if (IsEnabled_1405EA910())
            pRing = (Ring_1405EA910<0x13>*)(Registry_1405EA910() + 0xBC318);
        else
            pRing = (Ring_1405EA910<0x13>*)(Registry_1405EA910() + 0xBFA60);
        return Get_1405EA910(pRing, nIndex);
    }
    else if (pThis->nMode == 2)
    {
        if (!IsEnabled_1405EA910())
            return Get_1405EA910((Ring_1405EA910<3>*)(Registry_1405EA910() + 0xC31A8), nIndex);
    }
    return (Entry_1405EA910*)g_0000000141998DA0;
}
