struct UI
{
    char pad0[0xB9];
    bool bEnabled;   // 0xB9
};

extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
extern float g_0000000141EDE590;   // 0x0000000141EDE590

struct Entry_14065A260
{
    char aData[0x2E8];
};

// The entry handed back for an index that is out of range.
extern char g_0000000141A87FA0[];   // 0x0000000141A87FA0

void* sub_000000014065E330();   // 0x000000014065E330

// A fixed ring of entries: nHead is the oldest slot, nTail one past the newest.
template <unsigned long long N>
struct Ring_14065A260
{
    unsigned long long nHead;
    unsigned long long nTail;
    Entry_14065A260 aEntries[N];

    unsigned long long Size() const
    {
        return (nTail < nHead ? nTail + N : nTail) - nHead;
    }

    Entry_14065A260* At(unsigned long long nIndex)
    {
        return &aEntries[(nHead + nIndex) % N];
    }
};

struct Map_14065A260
{
    unsigned long long* pData;
    unsigned long long nCount;
};

struct Object_14065A260
{
    char pad0[0x200];
    int nMode;   // 0x200
};

inline char* Registry_14065A260()
{
    return (char*)sub_000000014065E330();
}

inline bool IsEnabled_14065A260()
{
    bool bEnabled;
    if (g_0000000141EF6910)
        bEnabled = g_0000000141EF6910->bEnabled;
    else
        bEnabled = g_0000000141EDE590 > 0.0f;
    return bEnabled;
}

template <unsigned long long N>
__forceinline Entry_14065A260* Get_14065A260(Ring_14065A260<N>* pRing, int nIndex)
{
    if (nIndex >= 0 && (unsigned long long)nIndex < pRing->Size())
        return pRing->At(nIndex);
    return (Entry_14065A260*)g_0000000141A87FA0;
}

// Returns the entry at an index in the ring the object's mode selects, or the empty entry.
// 0x000000014065A260
Entry_14065A260* sub_000000014065A260(Object_14065A260* pThis, int nIndex)
{
    if (pThis->nMode == 0)
    {
        bool bDirect = Registry_14065A260()[0xC3AF0] != 0;
        Ring_14065A260<0x401>* pRing = (Ring_14065A260<0x401>*)(Registry_14065A260() + 8);
        if (bDirect)
            return Get_14065A260(pRing, nIndex);
        Map_14065A260* pMap = (Map_14065A260*)(Registry_14065A260() + 0xBA300);
        if (nIndex >= 0 && (unsigned long long)nIndex < pMap->nCount)
        {
            unsigned long long nMapped = pMap->pData[nIndex];
            if (nMapped < pRing->Size())
                return pRing->At(nMapped);
        }
    }
    else if (pThis->nMode == 1)
    {
        Ring_14065A260<0x13>* pRing;
        if (IsEnabled_14065A260())
            pRing = (Ring_14065A260<0x13>*)(Registry_14065A260() + 0xBC318);
        else
            pRing = (Ring_14065A260<0x13>*)(Registry_14065A260() + 0xBFA60);
        return Get_14065A260(pRing, nIndex);
    }
    else if (pThis->nMode == 2)
    {
        if (!IsEnabled_14065A260())
            return Get_14065A260((Ring_14065A260<3>*)(Registry_14065A260() + 0xC31A8), nIndex);
    }
    return (Entry_14065A260*)g_0000000141A87FA0;
}
