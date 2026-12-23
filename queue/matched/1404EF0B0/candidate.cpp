extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0

struct ByteRange_140104BA0
{
    unsigned char* pBegin;                             // +0x00
    unsigned char* pEnd;                               // +0x08
    unsigned char* pLast;                              // +0x10
};
struct ByteVector_140104BA0;
struct Array_1401048D0;
struct ByteArray_0000000140104860;
ByteRange_140104BA0* InsertGap(ByteVector_140104BA0* pVector, ByteRange_140104BA0* pResult, unsigned char* pWhere, unsigned long long nCount);   // 0x0000000140105660
// iblis: differs the member written as a free function, with the result pointer in rdx, as the other callers have it
void* sub_00000001401048D0(Array_1401048D0* pArray, unsigned long long nRequired);   // 0x00000001401048D0
void sub_0000000140104860(ByteArray_0000000140104860* pArray, unsigned char* pDest);   // 0x0000000140104860
unsigned char* sub_000000014024D890(ByteVector_140104BA0* pVector, unsigned char* pWhere, const unsigned char* pFirst, const unsigned char* pLast);   // 0x000000014024D890

inline unsigned char* Copy_1404EF0B0(const unsigned char* pFirst, const unsigned char* pLast, unsigned char* pTo)
{
    for (; pFirst != pLast; ++pFirst, ++pTo)
        *pTo = *pFirst;
    return pTo;
}
struct ByteVector_1404EF0B0
{
    unsigned char* pData;                              // +0x00
    unsigned long long nSize;                          // +0x08
    unsigned long long nCapacity : 63;                 // +0x10
    unsigned long long bExternal : 1;

    void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned char* const pNew = static_cast<unsigned char*>(sub_00000001401048D0(reinterpret_cast<Array_1401048D0*>(this), nRequired));
            sub_0000000140104860(reinterpret_cast<ByteArray_0000000140104860*>(this), pNew);
            bExternal = 0;
            pData = pNew;
        }
    }
    void Insert(unsigned char* pWhere, const unsigned char* pFirst, const unsigned char* pLast)
    {
        ByteRange_140104BA0 tGap;
        InsertGap(reinterpret_cast<ByteVector_140104BA0*>(this), &tGap, pWhere, pLast - pFirst);
        unsigned char* pMid = tGap.pEnd;
        const unsigned long long nAssigned = pMid - tGap.pBegin;
        if (nAssigned)
        {
            memcpy(tGap.pBegin, pFirst, nAssigned);
            pFirst += nAssigned;
        }
        Copy_1404EF0B0(pFirst, pLast, pMid);
    }
    template <class Value>
    void Append(const Value& tValue)
    {
        Insert(pData + nSize, reinterpret_cast<const unsigned char*>(&tValue), reinterpret_cast<const unsigned char*>(&tValue) + sizeof(Value));
    }
};
struct Text_1404EF0B0
{
    const unsigned char* pBegin;                       // +0x00
    const unsigned char* pEnd;                         // +0x08
};
struct Queues_1404EF0B0
{
    char _unk0x00000[0x8];
    ByteVector_1404EF0B0 tFirst;                   // +0x00008
    char _unk0x00020[0x10020 - 0x20];
    ByteVector_1404EF0B0 tSecond;                  // +0x10020

    void Add(int nValue, const Text_1404EF0B0* pText);
};

// Queues a packet with its length and a number in front; the packet's first byte picks the queue.
// 0x1404EF0B0
void Queues_1404EF0B0::Add(int nValue, const Text_1404EF0B0* pText)
{
    ByteVector_1404EF0B0& tQueue = *pText->pBegin >= 0x67 ? tSecond : tFirst;
    tQueue.Reserve(tQueue.nSize + (pText->pEnd - pText->pBegin) + 6);
    const unsigned short nLength = static_cast<unsigned short>(pText->pEnd - pText->pBegin);
    tQueue.Append(nLength);
    tQueue.Append(nValue);
    sub_000000014024D890(reinterpret_cast<ByteVector_140104BA0*>(&tQueue), tQueue.pData + tQueue.nSize, pText->pBegin, pText->pEnd);
}
