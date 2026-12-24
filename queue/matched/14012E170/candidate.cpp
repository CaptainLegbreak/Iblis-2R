// Rebuilds the 0x566-byte packet of 138 ten-byte entries from the given entries and puts it in the queue's buffer.
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memset, memcpy)
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

#pragma pack(push, 1)
struct D2UnknownStrc
{
    int n0;                                 // 0x00
    unsigned short n4;                      // 0x04
    int n6;                                 // 0x06
};
D2UnknownStrc* sub_000000014012A5E0(D2UnknownStrc* pThis);   // 0x000000014012A5E0
struct Entry_14012E170 : D2UnknownStrc
{
    __forceinline Entry_14012E170() { sub_000000014012A5E0(this); }
};
struct Entries_14012E170
{
    Entry_14012E170 aEntries[138];
};
struct Packet_14012E170
{
    unsigned short nHeader;                 // 0x00
    Entry_14012E170 aEntries[138];          // 0x02
};
#pragma pack(pop)

struct ByteVector_1400E84F0
{
    unsigned char* pBegin;   // 0x00
    unsigned char* pEnd;     // 0x08
    unsigned char* pCap;     // 0x10
};
unsigned char* sub_000000014075C7B0(ByteVector_1400E84F0* pVector, unsigned char* pWhere, unsigned long long nCount, const unsigned char* pValue);   // 0x000000014075C7B0

inline unsigned char* Copy_14012E170(const unsigned char* pFirst, const unsigned char* pLast, unsigned char* pDest)
{
    unsigned long long n = pLast - pFirst;
    memcpy(pDest, pFirst, n);
    return pDest + n;
}
struct Bytes_14012E170
{
    unsigned char* pData;                   // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    unsigned char* Erase(unsigned char* pFirst, unsigned char* pLast)
    {
        if (pFirst != pLast)
        {
            unsigned long long nTail = pData + nSize - pLast;
            memcpy(pFirst, pLast, nTail);
            nSize = pFirst + nTail - pData;
        }
        return pFirst;
    }
    void Resize(unsigned long long nNew, const unsigned char& nValue = 0)
    {
        if (nSize > nNew)
            Erase(pData + nNew, pData + nSize);
        else if (nSize < nNew)
            sub_000000014075C7B0((ByteVector_1400E84F0*)this, pData + nSize, nNew - nSize, &nValue);
    }
};
struct Queue_14012E170
{
    _RTL_SRWLOCK tLock;                     // 0x00
    Bytes_14012E170 tBuffer;                // 0x08
    unsigned char pad20[0x38];              // 0x20
    int nState;                             // 0x58
};

// 0x000000014012E170
void sub_000000014012E170(Queue_14012E170* pQueue, const Entries_14012E170* pEntries)
{
    Packet_14012E170 tPacket = Packet_14012E170();
    tPacket.nHeader = 0x25;
    for (int i = 0; i < 138; ++i)
        tPacket.aEntries[i].n4 = 0xFFFF;
    { auto nSize = sizeof(tPacket.aEntries); memcpy(tPacket.aEntries, pEntries, nSize); }   // non-original: the size in a local gives the original's home slots
    AcquireSRWLockExclusive(&pQueue->tLock);
    pQueue->tBuffer.Resize(sizeof(tPacket));
    memcpy(pQueue->tBuffer.pData, &tPacket, sizeof(tPacket));
    pQueue->nState = 4;
    ReleaseSRWLockExclusive(&pQueue->tLock);
}
