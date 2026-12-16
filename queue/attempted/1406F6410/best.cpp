extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma function(memcpy)

void sub_00000001406F64B0(void* pArg0, void* pArg1, int nArg2);   // 0x00000001406F64B0

typedef void (*Callback_1406F6410)(void*, void*, int);

struct Listener_1406F6410
{
    Callback_1406F6410 pfnCallback;   // 0x00
    void* pContext;                   // 0x08
};

struct ListenerVector_1406F6410
{
    Listener_1406F6410* pBegin;   // 0x00
    Listener_1406F6410* pEnd;     // 0x08
};

struct Owner_1406F6410
{
    void* pUnknown;                       // 0x00
    ListenerVector_1406F6410* pListeners; // 0x08
};

struct IsOurs_1406F6410
{
    bool operator()(const Listener_1406F6410& tListener) const
    {
        return tListener.pfnCallback == sub_00000001406F64B0 && tListener.pContext == nullptr;
    }
};

template <class T, class Pred>
inline T* FindIf_1406F6410(T* pFirst, T* pLast, Pred tPred)
{
    for (; pFirst != pLast; ++pFirst)
    {
        if (tPred(*pFirst))
            break;
    }
    return pFirst;
}

template <class T, class Pred>
inline T* RemoveIf_1406F6410(T* pFirst, T* pLast, Pred tPred)
{
    pFirst = FindIf_1406F6410(pFirst, pLast, tPred);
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

inline void Erase_1406F6410(ListenerVector_1406F6410* pVector, Listener_1406F6410* pFirst, Listener_1406F6410* pLast)
{
    if (pFirst != pLast)
    {
        unsigned long long nTail = (char*)pVector->pEnd - (char*)pLast;
        memcpy(pFirst, pLast, nTail);
        pVector->pEnd = (Listener_1406F6410*)((char*)pFirst + nTail);
    }
}

// Removes every context-free listener registered with 0x1406F64B0 (remove_if, then erase the tail).
// 0x00000001406F6410
void sub_00000001406F6410(Owner_1406F6410* pOwner)
{
    ListenerVector_1406F6410* pVector = pOwner->pListeners;
    IsOurs_1406F6410 tPred;
    Listener_1406F6410* pLast = pVector->pEnd;
    Erase_1406F6410(pVector, RemoveIf_1406F6410(pVector->pBegin, pVector->pEnd, tPred), pLast);
}
