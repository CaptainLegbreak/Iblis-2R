extern "C" void* __cdecl memmove(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0

void sub_00000001408BC020(void* pArg0, void* pArg1, int nArg2);   // 0x00000001408BC020

struct Entry_1408BBF80
{
    void (*pfnCallback)(void*, void*, int);     // 0x00
    void* pContext;                             // 0x08
};
struct Vector_1408BBF80
{
    Entry_1408BBF80* pBegin;    // 0x00
    Entry_1408BBF80* pEnd;      // 0x08
};
struct Owner_1408BBF80
{
    void* p00;                  // 0x00
    Vector_1408BBF80* pVector;  // 0x08
};

inline bool IsStale_1408BBF80(const Entry_1408BBF80& tEntry)
{
    return tEntry.pfnCallback == sub_00000001408BC020 && tEntry.pContext == nullptr;
}
inline Entry_1408BBF80* FindIf_1408BBF80(Entry_1408BBF80* pFirst, Entry_1408BBF80* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        if (IsStale_1408BBF80(*pFirst))
            break;
    }
    return pFirst;
}
inline Entry_1408BBF80* RemoveIf_1408BBF80(Entry_1408BBF80* pFirst, Entry_1408BBF80* pLast)
{
    pFirst = FindIf_1408BBF80(pFirst, pLast);
    Entry_1408BBF80* pNext = pFirst;
    if (pFirst != pLast)
    {
        while (++pNext != pLast)
        {
            if (!IsStale_1408BBF80(*pNext))
            {
                *pFirst = *pNext;
                ++pFirst;
            }
        }
    }
    return pFirst;
}
inline void Erase_1408BBF80(Vector_1408BBF80* pVector, Entry_1408BBF80* pFirst, Entry_1408BBF80* pLast)
{
    if (pFirst != pLast)
    {
        unsigned long long nBytes = (char*)pVector->pEnd - (char*)pLast;
        memmove(pFirst, pLast, nBytes);
        pVector->pEnd = (Entry_1408BBF80*)((char*)pFirst + nBytes);
    }
}

// Removes every entry that holds the 0x1408BC020 callback with no context.
// 0x00000001408BBF80
void sub_00000001408BBF80(Owner_1408BBF80* pOwner)
{
    Vector_1408BBF80* pVector = pOwner->pVector;
    Entry_1408BBF80* pLast = pVector->pEnd;
    Erase_1408BBF80(pVector, RemoveIf_1408BBF80(pVector->pBegin, pLast), pLast);
}
