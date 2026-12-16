// Removes every registration of the callback 0x00000001408B8730 that has no context from the owner's
// callback list (a vector of { callback, context } pairs), the remove_if + erase idiom.
extern "C" void* memmove(void* pDest, const void* pSource, unsigned long long nSize);   // 0x00000001415714E0

void sub_00000001408B8730(void* pArg0, void* pArg1, int nArg2);   // 0x00000001408B8730

struct CallbackEntry_1408B8690
{
    void (*pfnCallback)(void*, void*, int);     // 0x00
    void* pContext;                             // 0x08
};

struct CallbackList_1408B8690
{
    CallbackEntry_1408B8690* pFirst;            // 0x00
    CallbackEntry_1408B8690* pLast;             // 0x08
    CallbackEntry_1408B8690* pEnd;              // 0x10
};

struct Owner_1408B8690
{
    void* pUnk00;                               // 0x00
    CallbackList_1408B8690* pList;              // 0x08
};

struct Key_1408B8690
{
    void (*pfnCallback)(void*, void*, int);
    void* pContext;
};

__forceinline bool IsKey_1408B8690(const CallbackEntry_1408B8690* pEntry, const Key_1408B8690& tKey)
{
    return pEntry->pfnCallback == tKey.pfnCallback && pEntry->pContext == tKey.pContext;
}

__forceinline CallbackEntry_1408B8690* FindIf_1408B8690(CallbackEntry_1408B8690* pFirst, CallbackEntry_1408B8690* pLast, const Key_1408B8690& tKey)
{
    for (; pFirst != pLast; ++pFirst)
    {
        if (IsKey_1408B8690(pFirst, tKey))
            break;
    }
    return pFirst;
}

__forceinline CallbackEntry_1408B8690* RemoveIf_1408B8690(CallbackEntry_1408B8690* pFirst, CallbackEntry_1408B8690* pLast, const Key_1408B8690& tKey)
{
    pFirst = FindIf_1408B8690(pFirst, pLast, tKey);
    CallbackEntry_1408B8690* pNext = pFirst;
    if (pFirst != pLast)
    {
        while (++pNext != pLast)
        {
            if (!IsKey_1408B8690(pNext, tKey))
            {
                *pFirst = *pNext;
                ++pFirst;
            }
        }
    }
    return pFirst;
}

__forceinline void Erase_1408B8690(CallbackList_1408B8690* pList, CallbackEntry_1408B8690* pFirst, CallbackEntry_1408B8690* pLast)
{
    if (pFirst != pLast)
    {
        unsigned long long nCount = (char*)pList->pLast - (char*)pLast;
        memmove(pFirst, pLast, nCount);
        pList->pLast = (CallbackEntry_1408B8690*)((char*)pFirst + nCount);
    }
}

// 0x00000001408B8690
void sub_00000001408B8690(Owner_1408B8690* pOwner)
{
    CallbackList_1408B8690* pList = pOwner->pList;
    Key_1408B8690 tKey = { sub_00000001408B8730, nullptr };
    CallbackEntry_1408B8690* pLast = pList->pLast;
    Erase_1408B8690(pList, RemoveIf_1408B8690(pList->pFirst, pLast, tKey), pLast);
}
