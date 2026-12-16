extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);

void sub_0000000140929220(void* pContext);   // 0x0000000140929220

struct Callback_140929180
{
    void (*pfnCallback)(void*);
    void* pContext;
};

struct CallbackList_140929180
{
    Callback_140929180* pBegin;
    Callback_140929180* pEnd;
};

struct Owner_140929180
{
    char pad0x00[0x08];
    CallbackList_140929180* pList;          // 0x08
};

struct IsCallback_140929180
{
    void (*pfnCallback)(void*);
    void* pContext;

    bool operator()(const Callback_140929180& tEntry) const
    {
        return tEntry.pfnCallback == pfnCallback && tEntry.pContext == pContext;
    }
};

inline Callback_140929180* FindIf(Callback_140929180* pFirst, Callback_140929180* pLast, const IsCallback_140929180& tPred)
{
    for (; pFirst != pLast; ++pFirst)
    {
        if (tPred(*pFirst))
            break;
    }
    return pFirst;
}

inline Callback_140929180* RemoveIf(Callback_140929180* pFirst, Callback_140929180* pLast, const IsCallback_140929180& tPred)
{
    pFirst = FindIf(pFirst, pLast, tPred);
    if (pFirst != pLast)
    {
        for (Callback_140929180* pNext = pFirst + 1; pNext != pLast; ++pNext)
        {
            if (!tPred(*pNext))
                *pFirst++ = *pNext;
        }
    }
    return pFirst;
}

inline void RemoveCallback(CallbackList_140929180* pList, void (*pfnCallback)(void*), void* pContext)
{
    IsCallback_140929180 tPred = { pfnCallback, pContext };
    Callback_140929180* pLast = pList->pEnd;
    Callback_140929180* pFirst = RemoveIf(pList->pBegin, pLast, tPred);
    if (pFirst != pLast)
    {
        unsigned long long nBytes = (char*)pList->pEnd - (char*)pLast;
        memcpy(pFirst, pLast, nBytes);
        pList->pEnd = (Callback_140929180*)((char*)pFirst + nBytes);
    }
}

// 0x0000000140929180
void sub_0000000140929180(Owner_140929180* pThis)
{
    RemoveCallback(pThis->pList, sub_0000000140929220, nullptr);
}
