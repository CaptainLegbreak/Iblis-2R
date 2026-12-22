#include <string.h>

struct Allocator_1412C7DC0
{
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Free(void* p);                    // 0x20
};

struct Message_1412C7DC0
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08
    long long nCapacity;        // 0x10  negative when the data is not owned
    char pad18[0x10];
};

struct Connection_1412C7DC0
{
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void Unknown40();
    virtual void Unknown48();
    virtual unsigned long long GetReadableSize();  // 0x50

    char pad08[0x178];
    Message_1412C7DC0** ppBlocks;       // 0x180
    unsigned long long nMapSize;        // 0x188
    unsigned long long nOffset;         // 0x190
    unsigned long long nSize;           // 0x198

    Message_1412C7DC0& Front()
    {
        return ppBlocks[(nOffset >> 3) & (nMapSize - 1)][nOffset & 7];
    }
};

Allocator_1412C7DC0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// Copies up to nMax bytes of the front queued message into pOut. A message read whole is popped (its data freed
// when owned); otherwise the bytes read are cut from its start.
// 0x00000001412C7DC0
void sub_00000001412C7DC0(Connection_1412C7DC0* pConn, void* pOut, unsigned long long nMax)
{
    unsigned long long nReadable = pConn->GetReadableSize();
    if (!nReadable)
        return;
    if (nReadable < nMax)
        nMax = nReadable;
    {
        Message_1412C7DC0& tFront = pConn->Front();
        unsigned long long nCopy = tFront.nSize;
        if (nMax < nCopy)
            nCopy = nMax;
        if (nCopy)
            memcpy(pOut, tFront.pData, nCopy);
    }
    if (nMax != nReadable)
    {
        Message_1412C7DC0& tFront = pConn->Front();
        unsigned long long nSize = tFront.nSize;
        unsigned long long nCut = nMax;
        if (nSize < nCut)
            nCut = nSize;
        if (!nCut)
            return;
        nSize -= nCut;
        if (nSize)
            memcpy(tFront.pData, tFront.pData + nCut, nSize);
        tFront.pData[nSize] = 0;
        tFront.nSize = nSize;
    }
    else
    {
        Message_1412C7DC0& tFront = pConn->Front();
        if (tFront.nCapacity >= 0)
        {
            char* pData = tFront.pData;
            sub_0000000140BB4BD0()->Free(pData);
        }
        --pConn->nSize;
        ++pConn->nOffset;
    }
}
