extern "C" void* __cdecl memmove(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0

void sub_00000001408B87E0(void* pArg0, void* pArg1, int nArg2);   // 0x00000001408B87E0

struct Entry_1408B8740
{
    void (*pfnCallback)(void*, void*, int);     // 0x00
    void* pContext;                             // 0x08
};
struct Vector_1408B8740
{
    Entry_1408B8740* pBegin;    // 0x00
    Entry_1408B8740* pEnd;      // 0x08
};
struct Owner_1408B8740
{
    void* p00;                  // 0x00
    Vector_1408B8740* pVector;  // 0x08
};

inline bool IsStale_1408B8740(const Entry_1408B8740& tEntry)
{
    return tEntry.pfnCallback == sub_00000001408B87E0 && tEntry.pContext == nullptr;
}
inline Entry_1408B8740* FindIf_1408B8740(Entry_1408B8740* pFirst, Entry_1408B8740* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        if (IsStale_1408B8740(*pFirst))
            break;
    }
    return pFirst;
}
inline Entry_1408B8740* RemoveIf_1408B8740(Entry_1408B8740* pFirst, Entry_1408B8740* pLast)
{
    pFirst = FindIf_1408B8740(pFirst, pLast);
    Entry_1408B8740* pNext = pFirst;
    if (pFirst != pLast)
    {
        while (++pNext != pLast)
        {
            if (!IsStale_1408B8740(*pNext))
            {
                *pFirst = *pNext;
                ++pFirst;
            }
        }
    }
    return pFirst;
}
inline void Erase_1408B8740(Vector_1408B8740* pVector, Entry_1408B8740* pFirst, Entry_1408B8740* pLast)
{
    if (pFirst != pLast)
    {
        unsigned long long nBytes = (char*)pVector->pEnd - (char*)pLast;
        memmove(pFirst, pLast, nBytes);
        pVector->pEnd = (Entry_1408B8740*)((char*)pFirst + nBytes);
    }
}

// Removes every entry that holds the 0x1408B87E0 callback with no context.
// 0x00000001408B8740
void sub_00000001408B8740(Owner_1408B8740* pOwner)
{
    Vector_1408B8740* pVector = pOwner->pVector;
    Entry_1408B8740* pLast = pVector->pEnd;
    Erase_1408B8740(pVector, RemoveIf_1408B8740(pVector->pBegin, pLast), pLast);
}
