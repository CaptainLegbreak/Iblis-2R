// takes in a packet of effects: each record becomes one entry of the waiting list
#include <new>
#include <string.h>
struct IMemory_1400FFC50
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_1400FFC50
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_1400FFC50* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_1400FFC50* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct Guid_1400FFC50
{
    unsigned int n1;
    unsigned short n2;
    unsigned short n3;
    unsigned char a4[8];
};
#pragma pack(push, 1)
struct Point_1400FFC50
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
struct Record_1400FFC50
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    unsigned char n08;                      // 0x08
    int n09;                                // 0x09
    unsigned char n0D;                      // 0x0D
    Point_1400FFC50 tAt;                    // 0x0E
    signed char nStepX;                     // 0x16
    signed char nStepY;                     // 0x17
    unsigned short n18;                     // 0x18
    unsigned short n1A;                     // 0x1A
    unsigned char n1C;                      // 0x1C
    unsigned char n1D;                      // 0x1D
    int n1E;                                // 0x1E
    int n22;                                // 0x22
    int n26;                                // 0x26
    unsigned char n2A;                      // 0x2A
    int n2B;                                // 0x2B
    int n2F;                                // 0x2F
    Guid_1400FFC50 t33;                     // 0x33
};
struct Packet_1400FFC50
{
    char a00[5];                            // 0x00
    int n05;                                // 0x05
    int n09;                                // 0x09
    unsigned short n0D;                     // 0x0D
    unsigned char n0F;                      // 0x0F
    int n10;                                // 0x10
    unsigned char nRecords;                 // 0x14
    Record_1400FFC50 aRecords[1];           // 0x15
};
#pragma pack(pop)
struct Effect_1400FFC50
{
    unsigned short n00;                     // 0x00
    int nX;                                 // 0x04
    int nY;                                 // 0x08
    int nToX;                               // 0x0C
    int nToY;                               // 0x10
    int n14;                                // 0x14
    int n18;                                // 0x18
    unsigned char n1C;                      // 0x1C
    int n20;                                // 0x20
    unsigned char n24;                      // 0x24
    unsigned short n26;                     // 0x26
    unsigned short n28;                     // 0x28
    int n2C;                                // 0x2C
    unsigned char n30;                      // 0x30
    unsigned char n31;                      // 0x31
    unsigned char n32;                      // 0x32
    int n34;                                // 0x34
    int n38;                                // 0x38
    int n3C;                                // 0x3C
    unsigned char n40;                      // 0x40
    int n44;                                // 0x44
    int n48;                                // 0x48
    Guid_1400FFC50 t4C;                     // 0x4C
};
struct Item_1400FFC50
{
    Effect_1400FFC50 tEffect;               // 0x00
    int n5C;                                // 0x5C
    int n60;                                // 0x60

    __forceinline Item_1400FFC50(const Effect_1400FFC50& t, const int& n1, const int& n2) : tEffect(t), n5C(n1), n60(n2) {}
};
struct Vector_1400FFC50
{
    Item_1400FFC50* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_1400FFC50* const pMemory = sub_0000000140BB4BD0();
        void* (*const pAllocate)(IMemory_1400FFC50*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_1400FFC50**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Item_1400FFC50* p, Item_1400FFC50* pEnd, Item_1400FFC50* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_1400FFC50(*p);
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_1400FFC50* const pNew = static_cast<Item_1400FFC50*>(Allocate(nNew * sizeof(Item_1400FFC50), 16));
            MoveRange(pData, pData + nSize, pNew);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline void Add(const Effect_1400FFC50& t, const int& n1, const int& n2)
    {
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        new (pData + nSize) Item_1400FFC50(t, n1, n2);
        ++nSize;
    }
};
static Vector_1400FFC50 g_0000000141E121F0;   // 0x0000000141E121F0
// iblis: differs the same global, seen through the types this unit names

// 0x00000001400FFC50
void sub_00000001400FFC50(const Packet_1400FFC50* pPacket)
{
    const int n1 = pPacket->n05;
    const int n2 = pPacket->n09;
    const unsigned short n00 = pPacket->n0D;
    const int n2C = pPacket->n10;
    const unsigned char n30 = pPacket->n0F;
    const unsigned int nRecords = pPacket->nRecords;
    for (unsigned int n = 0; n < nRecords; ++n)
    {
        const Record_1400FFC50* const p = &pPacket->aRecords[n];
        const Point_1400FFC50& tAt = p->tAt;
        Effect_1400FFC50 aAll[1];
        Effect_1400FFC50& t = aAll[0];
        t.n00 = n00;
        t.nX = tAt.nX;
        t.nY = tAt.nY;
        t.nToX = tAt.nX + p->nStepX;
        t.nToY = tAt.nY + p->nStepY;
        t.n14 = p->n00;
        t.n18 = p->n04;
        t.n1C = p->n08;
        t.n20 = p->n09;
        t.n24 = p->n0D;
        t.n26 = p->n1A;
        t.n28 = p->n18;
        t.n2C = n2C;
        t.n30 = n30;
        t.n31 = p->n1C;
        t.n32 = p->n1D;
        t.n34 = p->n1E;
        t.n38 = p->n22;
        t.n3C = p->n26;
        t.n40 = p->n2A;
        t.n44 = p->n2B;
        t.n48 = p->n2F;
        t.t4C = p->t33;
        g_0000000141E121F0.Add(t, n1, n2);
    }
}
