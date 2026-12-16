extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);

void sub_00000001405C5690(void* pContext);   // 0x00000001405C5690

struct Callback_1405C55F0
{
    void (*pfnCallback)(void*);
    void* pContext;
};

struct CallbackList_1405C55F0
{
    Callback_1405C55F0* pBegin;
    Callback_1405C55F0* pEnd;
};

struct Owner_1405C55F0
{
    char pad0x00[0x08];
    CallbackList_1405C55F0* pList;               // 0x08
};

struct IsCallback_1405C55F0
{
    void (*pfnCallback)(void*);
    void* pContext;

    bool operator()(const Callback_1405C55F0& tEntry) const
    {
        return tEntry.pfnCallback == pfnCallback && tEntry.pContext == pContext;
    }
};

inline Callback_1405C55F0* FindIf(Callback_1405C55F0* pFirst, Callback_1405C55F0* pLast, IsCallback_1405C55F0 tPred)
{
    for (; pFirst != pLast; ++pFirst)
    {
        if (tPred(*pFirst))
            break;
    }
    return pFirst;
}

inline Callback_1405C55F0* RemoveIf(Callback_1405C55F0* pFirst, Callback_1405C55F0* pLast, IsCallback_1405C55F0 tPred)
{
    pFirst = FindIf(pFirst, pLast, tPred);
    if (pFirst != pLast)
    {
        for (Callback_1405C55F0* pNext = pFirst + 1; pNext != pLast; ++pNext)
        {
            if (!tPred(*pNext))
                *pFirst++ = *pNext;
        }
    }
    return pFirst;
}

inline bool operator==(const Callback_1405C55F0& tLeft, const Callback_1405C55F0& tRight)
{
    return tLeft.pfnCallback == tRight.pfnCallback && tLeft.pContext == tRight.pContext;
}

__forceinline void RemoveCallback(CallbackList_1405C55F0* pList, const Callback_1405C55F0& tValue)
{
    Callback_1405C55F0* pLast = pList->pEnd;
    Callback_1405C55F0* pFirst = pList->pBegin;
    for (; pFirst != pLast; ++pFirst)
    {
        if (*pFirst == tValue)
            break;
    }
    if (pFirst != pLast)
    {
        for (Callback_1405C55F0* pNext = pFirst + 1; pNext != pLast; ++pNext)
        {
            if (!(*pNext == tValue))
                *pFirst++ = *pNext;
        }
    }
    if (pFirst != pLast)
    {
        unsigned long long nBytes = (char*)pList->pEnd - (char*)pLast;
        memcpy(pFirst, pLast, nBytes);
        pList->pEnd = (Callback_1405C55F0*)((char*)pFirst + nBytes);
    }
}

// 0x00000001405C55F0
void sub_00000001405C55F0(Owner_1405C55F0* pThis, void* pContext)
{
    Callback_1405C55F0 tValue = { sub_00000001405C5690, pContext };
    RemoveCallback(pThis->pList, tValue);
}
