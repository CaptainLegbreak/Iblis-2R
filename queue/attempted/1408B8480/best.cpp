// Removes every registration of callback 0x1408B8520 with no context from the owner's callback list.
extern "C" void* __cdecl memmove(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0

struct Callback_1408B8480
{
    void (*pfnCallback)();
    void* pContext;
};
struct CallbackList_1408B8480
{
    Callback_1408B8480* pBegin;
    Callback_1408B8480* pEnd;
    Callback_1408B8480* pCapacity;
};
struct Owner_1408B8480
{
    void* p00;
    CallbackList_1408B8480* pCallbacks;     // 0x08
};

void sub_00000001408B8520();   // 0x00000001408B8520

template <class T, class Pred>
inline T* FindIf_1408B8480(T* pFirst, T* pLast, Pred pred)
{
    for (; pFirst != pLast; ++pFirst)
    {
        if (pred(*pFirst))
            break;
    }
    return pFirst;
}

template <class T, class Pred>
inline T* RemoveIf_1408B8480(T* pFirst, T* pLast, Pred pred)
{
    pFirst = FindIf_1408B8480(pFirst, pLast, pred);
    T* pNext = pFirst;
    if (pFirst != pLast)
    {
        while (++pFirst != pLast)
        {
            if (!pred(*pFirst))
            {
                *pNext = *pFirst;
                ++pNext;
            }
        }
    }
    return pNext;
}

inline void Erase_1408B8480(CallbackList_1408B8480* pList, Callback_1408B8480* pFirst, Callback_1408B8480* pLast)
{
    if (pFirst != pLast)
    {
        unsigned long long nBytes = (char*)pList->pEnd - (char*)pLast;
        memmove(pFirst, pLast, nBytes);
        pList->pEnd = (Callback_1408B8480*)((char*)pFirst + nBytes);
    }
}

// 0x00000001408B8480
void sub_00000001408B8480(Owner_1408B8480* pOwner)
{
    CallbackList_1408B8480* pList = pOwner->pCallbacks;
    Callback_1408B8480 tTarget = { sub_00000001408B8520, nullptr };
    Callback_1408B8480* pLast = pList->pEnd;
    Erase_1408B8480(pList, RemoveIf_1408B8480(pList->pBegin, pLast, [&](const Callback_1408B8480& tCallback) {
        return tCallback.pfnCallback == tTarget.pfnCallback && tCallback.pContext == tTarget.pContext;
    }), pLast);
}
