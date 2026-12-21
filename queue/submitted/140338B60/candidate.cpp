#include <string.h>

template <class T>
struct Vector_140338B60
{
    T* pData;                           // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity;       // 0x10

    T* begin() { return pData; }
    T* end() { return pData + nSize; }
    void erase(T* pFirst, T* pLast)
    {
        if ((char*)pFirst - (char*)pLast)
        {
            unsigned long long nTail = (unsigned long long)(end() - pLast);
            memcpy(pFirst, pLast, nTail * sizeof(T));
            nSize = (unsigned long long)(pFirst + nTail - pData);
        }
    }
};

struct Watch_140338B60
{
    int nPlayer;                        // 0x00
    int nUnknown04;                     // 0x04
    long long nUnknown08;               // 0x08
};

struct Group_140338B60
{
    unsigned int nHash;                 // 0x00
    Vector_140338B60<int> aPlayers;     // 0x08
    char unk20[0x20];
};

struct Player_140338B60
{
    char unk000[0x2F0];
    bool bRegistered;                   // 0x2F0
    char unk2F1[0xA98 - 0x2F1];
    unsigned int nHash;                 // 0xA98
};

struct Manager_140338B60
{
    char unk0000[0x1D0];
    Player_140338B60* apPlayers[(0x5820 - 0x1D0) / 8];      // 0x01D0
    Vector_140338B60<Watch_140338B60> aWatches;             // 0x5820
    char unk5838[0x18A40 - 0x5838];
    Vector_140338B60<Group_140338B60> aGroups;              // 0x18A40

    bool Remove(int nPlayer);
};

template <class It, class Pred>
inline It FindIf_140338B60(It first, It last, Pred pred)
{
    for (; first != last; ++first)
        if (pred(*first))
            break;
    return first;
}
template <class It, class Out, class Pred>
inline Out RemoveCopyIf_140338B60(It first, It last, Out dest, Pred pred)
{
    for (; first != last; ++first)
    {
        if (!pred(*first))
        {
            *dest = *first;
            ++dest;
        }
    }
    return dest;
}
template <class It, class Pred>
inline It RemoveIf_140338B60(It first, It last, Pred pred)
{
    first = FindIf_140338B60(first, last, pred);
    It dest = first;
    for (; first != last; ++first)
    {
        if (!pred(*first))
        {
            *dest = *first;
            ++dest;
        }
    }
    return dest;
}
static inline Group_140338B60* LowerBound_140338B60(Group_140338B60* first, Group_140338B60* last, unsigned int nHash)
{
    while (first != last)
    {
        Group_140338B60* mid = first + (last - first) / 2;
        if (mid->nHash < nHash)
            first = mid + 1;
        else
            last = mid;
    }
    return first;
}

// Takes a player out of his group (looked up by the player's hash) and out of the watch list.
// 0x0000000140338B60
bool Manager_140338B60::Remove(int nPlayer)
{
    if (aWatches.nSize <= 0)
        return false;
    Player_140338B60* pPlayer = apPlayers[nPlayer];
    if (!pPlayer)
        return false;
    if (pPlayer->bRegistered && pPlayer->nHash != 0x811C9DC5)
    {
        Group_140338B60* pGroup = LowerBound_140338B60(aGroups.begin(), aGroups.end(), pPlayer->nHash);
        if (pGroup != aGroups.end() && pGroup->nHash == pPlayer->nHash)
        {
            Vector_140338B60<int>& rPlayers = pGroup->aPlayers;
            int* pLast = rPlayers.end();
            rPlayers.erase(RemoveIf_140338B60(rPlayers.begin(), pLast, [nPlayer](int n) { return n == nPlayer; }), pLast);
        }
    }
    pPlayer->bRegistered = false;
    Watch_140338B60* pEnd = aWatches.end();
    for (Watch_140338B60* p = aWatches.begin(); p != pEnd; ++p)
    {
        if (p->nPlayer == nPlayer)
        {
            Watch_140338B60* pDest = p;
            while (++p != pEnd)
                if (p->nPlayer != nPlayer)
                    { *pDest = *p; ++pDest; }
            aWatches.erase(pDest, pEnd);
            return true;
        }
    }
    return true;
}
