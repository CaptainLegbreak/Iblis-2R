// Queues a packet on the connection: picks the buffer by the packet's first byte, grows it when needed, appends the
// packet's 16-bit length and its bytes, and records the time.
void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0
union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141D1CA38;   // 0x0000000141D1CA38

inline unsigned long long TIME_GetNanoseconds()
{
    _LARGE_INTEGER tCounter;
    QueryPerformanceCounter(&tCounter);
    const unsigned long long nCounter = tCounter.QuadPart;
    const unsigned long long nFrequency = g_0000000141D1CA38();
    const unsigned long long nWhole = nCounter / nFrequency;
    const unsigned long long nPart = nCounter % nFrequency;
    return nWhole * 1000000000 + nPart * 1000000000 / nFrequency;
}

struct Array_1401048D0
{
    char* pData;                                // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};
void* sub_00000001401048D0(Array_1401048D0* pArray, unsigned long long nRequired);   // 0x00000001401048D0
struct ByteArray_0000000140104860;
void sub_0000000140104860(ByteArray_0000000140104860* pArray, unsigned char* pDest);   // 0x0000000140104860

struct ByteRange_140104BA0
{
    unsigned char* pBegin;   // 0x00
    unsigned char* pEnd;     // 0x08
    unsigned long long nUnknown10;   // 0x10
};
struct ByteVector_140104BA0
{
    unsigned char* pBegin;   // 0x00
    unsigned char* pEnd;     // 0x08
    unsigned char* pCap;     // 0x10
};
ByteRange_140104BA0* sub_0000000140105660(ByteVector_140104BA0* pVector, ByteRange_140104BA0* pResult, unsigned char* pWhere, unsigned long long nCount);   // 0x0000000140105660
unsigned char* sub_000000014024D890(ByteVector_140104BA0* pVector, unsigned char* pWhere, const unsigned char* pFirst, const unsigned char* pLast);   // 0x000000014024D890

// The insert 0x140104BA0, inlined: the first part of the gap with memcpy, the rest byte by byte.
inline unsigned char* Insert_1404EE190(ByteVector_140104BA0* pVector, unsigned char* pWhere, const unsigned char* pFirst, const unsigned char* pLast)
{
    long long nOffset = pWhere - pVector->pBegin;
    ByteRange_140104BA0 tGap;
    sub_0000000140105660(pVector, &tGap, pWhere, pLast - pFirst);
    unsigned char* pMid = tGap.pEnd;
    unsigned long long nSize = pMid - tGap.pBegin;
    const unsigned char* pSrc = pFirst;
    if (nSize)
    {
        memcpy(tGap.pBegin, pSrc, nSize);
        pSrc += nSize;
    }
    for (const unsigned char* p = pSrc; p != pLast; ++p)
        pMid[p - pSrc] = *p;
    return pVector->pBegin + nOffset;
}

struct Packet_1404EE190
{
    const unsigned char* pData;             // 0x00
    unsigned long long nLength;             // 0x08
};

struct Connection_1404EE190
{
    char unk0x00000[0x28];
    unsigned long long nLastQueued;         // 0x28
    char unk0x00030[0x2F8 - 0x30];
    Array_1401048D0 tLowQueue;              // 0x2F8
    char unk0x00310[0x10310 - 0x310];
    Array_1401048D0 tHighQueue;             // 0x10310
};

// 0x00000001404EE190
void sub_00000001404EE190(Connection_1404EE190* pThis, Packet_1404EE190* pPacket)
{
    Array_1401048D0* pQueue = pPacket->pData[0] >= 0xAF ? &pThis->tHighQueue : &pThis->tLowQueue;
    if (pQueue->nCount + pPacket->nLength + 2 > pQueue->nCapacity)
    {
        unsigned char* pData = (unsigned char*)sub_00000001401048D0(pQueue, pQueue->nCount + pPacket->nLength + 2);
        sub_0000000140104860((ByteArray_0000000140104860*)pQueue, pData);
        pQueue->bNotOwned = 0;
        pQueue->pData = (char*)pData;
    }
    unsigned short nLength = (unsigned short)pPacket->nLength;
    ByteVector_140104BA0* pVector = (ByteVector_140104BA0*)pQueue;
    Insert_1404EE190(pVector, (unsigned char*)pQueue->pData + pQueue->nCount, (const unsigned char*)&nLength, (const unsigned char*)&nLength + 2);
    sub_000000014024D890(pVector, (unsigned char*)pQueue->pData + pQueue->nCount, pPacket->pData, pPacket->pData + pPacket->nLength);
    unsigned long long nNow = TIME_GetNanoseconds();
    pThis->nLastQueued = nNow;
}
