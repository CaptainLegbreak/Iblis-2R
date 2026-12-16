// Removes every registration of the callback 0x00000001408B8890 that has no context from the owner's
// callback list (a vector of { callback, context } pairs), the remove_if + erase idiom.
extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);

void sub_00000001408B8890(void* pArg0, void* pArg1, int nArg2);   // 0x00000001408B8890

struct CallbackEntry_1408B87F0
{
    void (*pfnCallback)(void*, void*, int);     // 0x00
    void* pContext;                             // 0x08
};

struct CallbackList_1408B87F0
{
    CallbackEntry_1408B87F0* pFirst;            // 0x00
    CallbackEntry_1408B87F0* pLast;             // 0x08
    CallbackEntry_1408B87F0* pEnd;              // 0x10
};

struct Owner_1408B87F0
{
    void* pUnk00;                               // 0x00
    CallbackList_1408B87F0* pList;              // 0x08
};

struct Key_1408B87F0
{
    void (*pfnCallback)(void*, void*, int);
    void* pContext;
};

__forceinline bool IsKey_1408B87F0(const CallbackEntry_1408B87F0* pEntry, const Key_1408B87F0& tKey)
{
    return pEntry->pfnCallback == tKey.pfnCallback && pEntry->pContext == tKey.pContext;
}

__forceinline CallbackEntry_1408B87F0* FindIf_1408B87F0(CallbackEntry_1408B87F0* pFirst, CallbackEntry_1408B87F0* pLast, const Key_1408B87F0& tKey)
{
    for (; pFirst != pLast; ++pFirst)
    {
        if (IsKey_1408B87F0(pFirst, tKey))
            break;
    }
    return pFirst;
}

__forceinline CallbackEntry_1408B87F0* RemoveIf_1408B87F0(CallbackEntry_1408B87F0* pFirst, CallbackEntry_1408B87F0* pLast, const Key_1408B87F0& tKey)
{
    pFirst = FindIf_1408B87F0(pFirst, pLast, tKey);
    CallbackEntry_1408B87F0* pNext = pFirst;
    if (pFirst != pLast)
    {
        while (++pNext != pLast)
        {
            if (!IsKey_1408B87F0(pNext, tKey))
            {
                *pFirst = *pNext;
                ++pFirst;
            }
        }
    }
    return pFirst;
}

__forceinline void Erase_1408B87F0(CallbackList_1408B87F0* pList, CallbackEntry_1408B87F0* pFirst, CallbackEntry_1408B87F0* pLast)
{
    if (pFirst != pLast)
    {
        unsigned long long nCount = (char*)pList->pLast - (char*)pLast;
        memcpy(pFirst, pLast, nCount);
        pList->pLast = (CallbackEntry_1408B87F0*)((char*)pFirst + nCount);
    }
}

// 0x00000001408B87F0
void sub_00000001408B87F0(Owner_1408B87F0* pOwner)
{
    CallbackList_1408B87F0* pList = pOwner->pList;
    Key_1408B87F0 tKey = { sub_00000001408B8890, nullptr };
    CallbackEntry_1408B87F0* pLast = pList->pLast;
    Erase_1408B87F0(pList, RemoveIf_1408B87F0(pList->pFirst, pLast, tKey), pLast);
}
