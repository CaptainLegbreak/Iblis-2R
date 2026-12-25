#pragma pack(push, 1)
struct Cell_140121090
{
    unsigned char nY;                       // 0x00
    unsigned char nX;                       // 0x01
};
struct Entry_140121090
{
    int nId;                                // 0x00
    Cell_140121090 tCell;                   // 0x04
    unsigned char nValue;                   // 0x06
};
struct Packet_140121090
{
    unsigned char nPacket;                  // 0x00
    int n01;                                // 0x01
    int n05;                                // 0x05
    int n09;                                // 0x09
    int n0D;                                // 0x0D
    int n11;                                // 0x11
    unsigned char n15;                      // 0x15
    unsigned char n16;                      // 0x16
    unsigned char n17;                      // 0x17
    unsigned char nLast;                    // 0x18 (the count, less one)
    Entry_140121090 aEntries[1];            // 0x19
};
#pragma pack(pop)
struct Item_140121090
{
    unsigned short nX0;                     // 0x00
    unsigned short nX1;                     // 0x02
    unsigned short nY0;                     // 0x04
    unsigned short nY1;                     // 0x06
    int nValue;
    int nId;                                // 0x0C
};
#include <string.h>
static __forceinline void Put(Entry_140121090*& p, const Entry_140121090& t) { *p++ = t; }
inline Cell_140121090 Pack(const Item_140121090& t) { Cell_140121090 c; c.nY = (unsigned char)((t.nY1 << 4) + (t.nY0 & 0xF)); c.nX = (unsigned char)((t.nX1 << 4) + (t.nX0 & 0xF)); return c; }
struct List_140121090
{
    const Item_140121090* pFirst;           // 0x00
    const Item_140121090* pLast;            // 0x08
    const Item_140121090* begin() const { return pFirst; }
    const Item_140121090* end() const { return pLast; }
};
void sub_0000000140120D50(void* pPacket, int nSize);   // 0x0000000140120D50

// Sends request 0x60: two units, two numbers and what is laid out on the grid, up to 256 entries.
// 0x0000000140121090
void sub_0000000140121090(unsigned char n15, int n01, int n05, unsigned char n16, int n09, int n0D, unsigned char n17, int n11, const Item_140121090* pFirst, const Item_140121090* pLast)
{
    struct
    {
        Packet_140121090 t;
        Entry_140121090 aMore[256];
    } tBuffer;
    Packet_140121090& t = tBuffer.t;
    t.n0D = n0D;
    t.n17 = n17;
    t.n11 = n11;
    t.n09 = n09;
    t.nPacket = 0x60;
    t.n15 = n15;
    t.n01 = n01;
    t.n05 = n05;
    t.n16 = n16;
    t.nLast = (unsigned char)(pLast - pFirst - 1);
    Entry_140121090* pEntry = t.aEntries;
    for (const Item_140121090* p = pFirst; p != pLast; ++p)
    {
        const Item_140121090 tItem = *p;
        Entry_140121090 tEntry;
        tEntry.nId = tItem.nId;
        tEntry.tCell.nY = (unsigned char)((tItem.nY1 << 4) + (tItem.nY0 & 0xF));
        tEntry.tCell.nX = (unsigned char)((tItem.nX1 << 4) + (tItem.nX0 & 0xF));
        tEntry.nValue = tItem.nValue;
        *pEntry++ = tEntry;
    }
    sub_0000000140120D50(&t, sizeof(Packet_140121090) + t.nLast * sizeof(Entry_140121090));
}
