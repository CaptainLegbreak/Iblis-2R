extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001414E2EA0

struct ByteRange_1400E84F0
{
    unsigned char* pBegin;                             // +0x00
    unsigned char* pEnd;                               // +0x08
    unsigned char* pLast;                              // +0x10
};
struct ByteVector_1400E84F0;
struct Array_1400E8220;
struct ByteArray_00000001400E81B0;
ByteRange_1400E84F0* InsertGap(ByteVector_1400E84F0* pVector, ByteRange_1400E84F0* pResult, unsigned char* pWhere, unsigned long long nCount);   // 0x00000001400E8FB0
// iblis: differs the member written as a free function, with the result pointer in rdx, as the other callers have it
void* sub_00000001400E8220(Array_1400E8220* pArray, unsigned long long nRequired);   // 0x00000001400E8220
void sub_00000001400E81B0(ByteArray_00000001400E81B0* pArray, unsigned char* pDest);   // 0x00000001400E81B0
unsigned char* sub_0000000140208540(ByteVector_1400E84F0* pVector, unsigned char* pWhere, const unsigned char* pFirst, const unsigned char* pLast);   // 0x0000000140208540

inline unsigned char* Copy_1404A20B0(const unsigned char* pFirst, const unsigned char* pLast, unsigned char* pTo)
{
    for (; pFirst != pLast; ++pFirst, ++pTo)
        *pTo = *pFirst;
    return pTo;
}
struct ByteVector_1404A20B0
{
    unsigned char* pData;                              // +0x00
    unsigned long long nSize;                          // +0x08
    unsigned long long nCapacity : 63;                 // +0x10
    unsigned long long bExternal : 1;

    void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned char* const pNew = static_cast<unsigned char*>(sub_00000001400E8220(reinterpret_cast<Array_1400E8220*>(this), nRequired));
            sub_00000001400E81B0(reinterpret_cast<ByteArray_00000001400E81B0*>(this), pNew);
            bExternal = 0;
            pData = pNew;
        }
    }
    void Insert(unsigned char* pWhere, const unsigned char* pFirst, const unsigned char* pLast)
    {
        ByteRange_1400E84F0 tGap;
        InsertGap(reinterpret_cast<ByteVector_1400E84F0*>(this), &tGap, pWhere, pLast - pFirst);
        unsigned char* pMid = tGap.pEnd;
        const unsigned long long nAssigned = pMid - tGap.pBegin;
        if (nAssigned)
        {
            memcpy(tGap.pBegin, pFirst, nAssigned);
            pFirst += nAssigned;
        }
        Copy_1404A20B0(pFirst, pLast, pMid);
    }
    template <class Value>
    void Append(const Value& tValue)
    {
        Insert(pData + nSize, reinterpret_cast<const unsigned char*>(&tValue), reinterpret_cast<const unsigned char*>(&tValue) + sizeof(Value));
    }
};
struct Text_1404A20B0
{
    const unsigned char* pBegin;                       // +0x00
    const unsigned char* pEnd;                         // +0x08
};
struct Queues_1404A20B0
{
    char _unk0x00000[0x8];
    ByteVector_1404A20B0 tFirst;                   // +0x00008
    char _unk0x00020[0x10020 - 0x20];
    ByteVector_1404A20B0 tSecond;                  // +0x10020

    void Add(int nValue, const Text_1404A20B0* pText);
};

// Queues a packet with its length and a number in front; the packet's first byte picks the queue.
// 0x1404A20B0
void Queues_1404A20B0::Add(int nValue, const Text_1404A20B0* pText)
{
    ByteVector_1404A20B0& tQueue = *pText->pBegin >= 0x67 ? tSecond : tFirst;
    tQueue.Reserve(tQueue.nSize + (pText->pEnd - pText->pBegin) + 6);
    const unsigned short nLength = static_cast<unsigned short>(pText->pEnd - pText->pBegin);
    tQueue.Append(nLength);
    tQueue.Append(nValue);
    sub_0000000140208540(reinterpret_cast<ByteVector_1400E84F0*>(&tQueue), tQueue.pData + tQueue.nSize, pText->pBegin, pText->pEnd);
}
