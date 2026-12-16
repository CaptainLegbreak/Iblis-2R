extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma function(memcpy)

void sub_0000000140836770(void* pArg0, void* pArg1, int nArg2);   // 0x0000000140836770

typedef void (*Callback_1408366D0)(void*, void*, int);

struct Listener_1408366D0
{
    Callback_1408366D0 pfnCallback;   // 0x00
    void* pContext;                   // 0x08
};

struct ListenerVector_1408366D0
{
    Listener_1408366D0* pBegin;   // 0x00
    Listener_1408366D0* pEnd;     // 0x08
};

struct Owner_1408366D0
{
    void* pUnknown;                       // 0x00
    ListenerVector_1408366D0* pListeners; // 0x08
};

struct IsOurs_1408366D0
{
    bool operator()(const Listener_1408366D0& tListener) const
    {
        return tListener.pfnCallback == sub_0000000140836770 && tListener.pContext == nullptr;
    }
};

template <class T, class Pred>
inline T* FindIf_1408366D0(T* pFirst, T* pLast, Pred tPred)
{
    for (; pFirst != pLast; ++pFirst)
    {
        if (tPred(*pFirst))
            break;
    }
    return pFirst;
}

template <class T, class Pred>
inline T* RemoveIf_1408366D0(T* pFirst, T* pLast, Pred tPred)
{
    pFirst = FindIf_1408366D0(pFirst, pLast, tPred);
    T* pNext = pFirst;
    if (pFirst != pLast)
    {
        while (++pFirst != pLast)
        {
            if (!tPred(*pFirst))
            {
                *pNext = *pFirst;
                ++pNext;
            }
        }
    }
    return pNext;
}

inline void Erase_1408366D0(ListenerVector_1408366D0* pVector, Listener_1408366D0* pFirst, Listener_1408366D0* pLast)
{
    if (pFirst != pLast)
    {
        unsigned long long nTail = (char*)pVector->pEnd - (char*)pLast;
        memcpy(pFirst, pLast, nTail);
        pVector->pEnd = (Listener_1408366D0*)((char*)pFirst + nTail);
    }
}

// Removes every context-free listener registered with 0x140836770 (remove_if, then erase the tail).
// 0x00000001408366D0
void sub_00000001408366D0(Owner_1408366D0* pOwner)
{
    ListenerVector_1408366D0* pVector = pOwner->pListeners;
    IsOurs_1408366D0 tPred;
    Listener_1408366D0* pLast = pVector->pEnd;
    Erase_1408366D0(pVector, RemoveIf_1408366D0(pVector->pBegin, pVector->pEnd, tPred), pLast);
}
