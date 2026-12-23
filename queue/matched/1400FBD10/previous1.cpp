// iblis: std:c++17
// One part of a list sent in pieces: the first part clears the list; the part's entries are appended; after the last
// part the list is applied.
#include <new>
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0

typedef void* Entry_140105440;

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_140105440
{
    Entry_140105440* pFirst;                        // 0x00
    Entry_140105440* pAssign;                       // 0x08
    Entry_140105440* pLast;                         // 0x10
};

struct Vector_140105440
{
    Entry_140105440* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

// noalias (non-original): the link had the bodies of the callees marked so and knew what they leave alone.
    __declspec(noalias) Gap_140105440 InsertGap(Entry_140105440* pPosition, unsigned long long n);   // 0x0000000140105440

    __forceinline void Append(const Entry_140105440* pFrom, const Entry_140105440* pEnd)
    {
        const Gap_140105440 tGap = InsertGap(pData + nSize, pEnd - pFrom);
        unsigned long long nAssign = tGap.pAssign - tGap.pFirst;
        if (nAssign != 0)
        {
            memcpy(tGap.pFirst, pFrom, (pFrom + nAssign - pFrom) * sizeof(Entry_140105440));
            pFrom += nAssign;
        }
        for (Entry_140105440* pTo = tGap.pAssign; pFrom != pEnd; ++pTo, ++pFrom)
            new (pTo) Entry_140105440(*pFrom);
    }
};

struct Lists_1400FBD10
{
    char unk0x000[0x408];
    Vector_140105440 tEntries;              // 0x408
};
extern Lists_1400FBD10* g_0000000141E11688;   // 0x0000000141E11688
// iblis: differs this unit's view of the global: the list at 0x408

#pragma pack(push, 2)
struct Packet_1400FBD10
{
    unsigned char nCommand;                 // 0x00
    unsigned char nCount;                   // 0x01
    unsigned short nPart;                   // 0x02
    unsigned short nParts;                  // 0x04
    Entry_140105440 aEntries[1];            // 0x06
};
#pragma pack(pop)

void sub_00000001400FB800();   // 0x00000001400FB800

// 0x00000001400FBD10
void sub_00000001400FBD10(Packet_1400FBD10* pPacket)
{
    if (pPacket->nPart == 1)
        g_0000000141E11688->tEntries.nSize = 0;
    if (pPacket->nCount)
    {
        const Entry_140105440* pEnd = &pPacket->aEntries[pPacket->nCount];
        g_0000000141E11688->tEntries.Append(&pPacket->aEntries[0], pEnd);
    }
    if (pPacket->nPart == pPacket->nParts)
        sub_00000001400FB800();
}
