// iblis: std:c++17
// One part of a list sent in pieces: the first part clears the list; the part's entries are appended; after the last
// part the list is applied.
#include <new>
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001414E2EA0

typedef void* Entry_1400E8D90;

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1400E8D90
{
    Entry_1400E8D90* pFirst;                        // 0x00
    Entry_1400E8D90* pAssign;                       // 0x08
    Entry_1400E8D90* pLast;                         // 0x10
};

struct Vector_1400E8D90
{
    Entry_1400E8D90* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

// noalias (non-original): the link had the bodies of the callees marked so and knew what they leave alone.
    __declspec(noalias) Gap_1400E8D90 InsertGap(Entry_1400E8D90* pPosition, unsigned long long n);   // 0x00000001400E8D90

    __forceinline void Append(const Entry_1400E8D90* pFrom, const Entry_1400E8D90* pEnd)
    {
        const Gap_1400E8D90 tGap = InsertGap(pData + nSize, pEnd - pFrom);
        unsigned long long nAssign = tGap.pAssign - tGap.pFirst;
        if (nAssign != 0)
        {
            memcpy(tGap.pFirst, pFrom, (pFrom + nAssign - pFrom) * sizeof(Entry_1400E8D90));
            pFrom += nAssign;
        }
        for (Entry_1400E8D90* pTo = tGap.pAssign; pFrom != pEnd; ++pTo, ++pFrom)
            new (pTo) Entry_1400E8D90(*pFrom);
    }
};

struct Settings_077F30
{
    char unk0x000[0x4E8];
    Vector_1400E8D90 tEntries;              // 0x408
};
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448

#pragma pack(push, 2)
struct Packet_1400DFA10
{
    unsigned char nCommand;                 // 0x00
    unsigned char nCount;                   // 0x01
    unsigned short nPart;                   // 0x02
    unsigned short nParts;                  // 0x04
    Entry_1400E8D90 aEntries[1];            // 0x06
};
#pragma pack(pop)

void sub_00000001400DF670();   // 0x00000001400DF670

// 0x00000001400DFA10
void sub_00000001400DFA10(Packet_1400DFA10* pPacket)
{
    if (pPacket->nPart == 1)
        g_0000000141D22448->tEntries.nSize = 0;
    if (pPacket->nCount)
    {
        const Entry_1400E8D90* pEnd = &pPacket->aEntries[pPacket->nCount];
        g_0000000141D22448->tEntries.Append(&pPacket->aEntries[0], pEnd);
    }
    if (pPacket->nPart == pPacket->nParts)
        sub_00000001400DF670();
}
