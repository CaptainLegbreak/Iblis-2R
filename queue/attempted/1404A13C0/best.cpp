// Queues a packet on the connection: picks the buffer by the packet's first byte, grows it when needed, appends the
// packet's 16-bit length and its bytes, and records the time.
void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001414E2EA0
union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860;   // 0x0000000141C2D860

inline unsigned long long TIME_GetNanoseconds()
{
    _LARGE_INTEGER tCounter;
    QueryPerformanceCounter(&tCounter);
    const unsigned long long nCounter = tCounter.QuadPart;
    const unsigned long long nFrequency = g_0000000141C2D860();
    const unsigned long long nWhole = nCounter / nFrequency;
    const unsigned long long nPart = nCounter % nFrequency;
    return nWhole * 1000000000 + nPart * 1000000000 / nFrequency;
}

struct Array_1400E8220
{
    char* pData;                                // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};
void* sub_00000001400E8220(Array_1400E8220* pArray, unsigned long long nRequired);   // 0x00000001400E8220
struct ByteArray_00000001400E81B0;
void sub_00000001400E81B0(ByteArray_00000001400E81B0* pArray, unsigned char* pDest);   // 0x00000001400E81B0

struct ByteRange_1400E84F0
{
    unsigned char* pBegin;   // 0x00
    unsigned char* pEnd;     // 0x08
    unsigned long long nUnknown10;   // 0x10
};
struct ByteVector_1400E84F0
{
    unsigned char* pBegin;   // 0x00
    unsigned char* pEnd;     // 0x08
    unsigned char* pCap;     // 0x10
};
ByteRange_1400E84F0* sub_00000001400E8FB0(ByteVector_1400E84F0* pVector, ByteRange_1400E84F0* pResult, unsigned char* pWhere, unsigned long long nCount);   // 0x00000001400E8FB0
unsigned char* sub_0000000140208540(ByteVector_1400E84F0* pVector, unsigned char* pWhere, const unsigned char* pFirst, const unsigned char* pLast);   // 0x0000000140208540

// The insert 0x1400E84F0, inlined: the first part of the gap with memcpy, the rest byte by byte.
inline unsigned char* Insert_1404A13C0(ByteVector_1400E84F0* pVector, unsigned char* pWhere, const unsigned char* pFirst, const unsigned char* pLast)
{
    long long nOffset = pWhere - pVector->pBegin;
    ByteRange_1400E84F0 tGap;
    sub_00000001400E8FB0(pVector, &tGap, pWhere, pLast - pFirst);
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

struct Packet_1404A13C0
{
    const unsigned char* pData;             // 0x00
    unsigned long long nLength;             // 0x08
};

struct Connection_1404A13C0
{
    char unk0x00000[0x28];
    unsigned long long nLastQueued;         // 0x28
    char unk0x00030[0x2F8 - 0x30];
    Array_1400E8220 tLowQueue;              // 0x2F8
    char unk0x00310[0x10310 - 0x310];
    Array_1400E8220 tHighQueue;             // 0x10310
};

// 0x00000001404A13C0
void sub_00000001404A13C0(Connection_1404A13C0* pThis, Packet_1404A13C0* pPacket)
{
    Array_1400E8220* pQueue = pPacket->pData[0] >= 0xAF ? &pThis->tHighQueue : &pThis->tLowQueue;
    if (pQueue->nCount + pPacket->nLength + 2 > pQueue->nCapacity)
    {
        unsigned char* pData = (unsigned char*)sub_00000001400E8220(pQueue, pQueue->nCount + pPacket->nLength + 2);
        sub_00000001400E81B0((ByteArray_00000001400E81B0*)pQueue, pData);
        pQueue->bNotOwned = 0;
        pQueue->pData = (char*)pData;
    }
    unsigned short nLength = (unsigned short)pPacket->nLength;
    ByteVector_1400E84F0* pVector = (ByteVector_1400E84F0*)pQueue;
    Insert_1404A13C0(pVector, (unsigned char*)pQueue->pData + pQueue->nCount, (const unsigned char*)&nLength, (const unsigned char*)&nLength + 2);
    sub_0000000140208540(pVector, (unsigned char*)pQueue->pData + pQueue->nCount, pPacket->pData, pPacket->pData + pPacket->nLength);
    unsigned long long nNow = TIME_GetNanoseconds();
    pThis->nLastQueued = nNow;
}
