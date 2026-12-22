#include <intrin.h>
// Sends one websocket frame: its header with the length and the mask, then the payload, masked when a mask is given.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0
struct Array_1401048D0;
__declspec(restrict) void* sub_00000001401048D0(Array_1401048D0* pArray, unsigned long long nRequired);   // 0x00000001401048D0
struct ByteArray_0000000140104860;
void sub_0000000140104860(ByteArray_0000000140104860* pArray, unsigned char* pDest);   // 0x0000000140104860

struct ByteRange_140104BA0
{
    unsigned char* pBegin;                  // 0x00
    unsigned char* pEnd;                    // 0x08
    unsigned char* pLast;                   // 0x10
};
struct Vector_140105660
{
    unsigned char* pData;                   // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bExternal : 1;

    __forceinline Vector_140105660() : pData(nullptr), nSize(0), nCapacity(0), bExternal(0) {}
    __forceinline ~Vector_140105660()
    {
        if (!bExternal)
        {
            unsigned char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
    ByteRange_140104BA0 InsertGap(unsigned char* pWhere, unsigned long long nCount);   // 0x0000000140105660
    // Appends a byte, which may be one of the vector's own. The caller holds the members in locals.
    __forceinline void PushBack(const unsigned char& tValue, unsigned char nValue, unsigned char*& pHeld, unsigned long long& nHeld, unsigned long long& nHeldCapacity)
    {
        const unsigned long long nIndex = &tValue - pHeld;
        const_cast<volatile unsigned char&>(tValue) = nValue;
        if (nHeld == nHeldCapacity && nHeldCapacity + 1 > nHeldCapacity)
        {
            pHeld = (unsigned char*)sub_00000001401048D0((Array_1401048D0*)this, nHeldCapacity + 1);
            sub_0000000140104860((ByteArray_0000000140104860*)this, pHeld);
            nHeld = nSize;
            pData = pHeld;
            bExternal = 0;
            nHeldCapacity = nCapacity;
        }
        if (nIndex < nHeld)
            pHeld[nHeld] = pHeld[nIndex];
        else
            pHeld[nHeld] = nValue;
        ++nHeld;
        nSize = nHeld;
    }
    __forceinline void Insert(unsigned char* pWhere, const unsigned char* pFirst, const unsigned char* pLast)
    {
        ByteRange_140104BA0 tGap = InsertGap(pWhere, pLast - pFirst);
        unsigned char* pMid = tGap.pEnd;
        const unsigned long long nAssigned = pMid - tGap.pBegin;
        if (nAssigned)
        {
            memcpy(tGap.pBegin, pFirst, nAssigned);
            pFirst += nAssigned;
        }
        for (const unsigned char* p = pFirst; p != pLast; ++p)
            pMid[p - pFirst] = *p;
    }
    __forceinline void InsertCopied(unsigned char* pWhere, const unsigned char* pFirst, const unsigned char* pLast)
    {
        ByteRange_140104BA0 tGap = InsertGap(pWhere, pLast - pFirst);
        const unsigned long long nAssigned = tGap.pEnd - tGap.pBegin;
        if (nAssigned)
        {
            memcpy(tGap.pBegin, pFirst, nAssigned);
            pFirst += nAssigned;
        }
        memcpy(tGap.pEnd, pFirst, pLast - pFirst);
    }
};
struct Mask_1413AA030
{
    bool bMasked;                           // 0x00
    unsigned char aKey[4];                  // 0x01
};
struct Sender_1413AA030
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(const unsigned char* const& pData, const unsigned long long& nSize);
};
// Bit 0 set: the slot holds a heap pointer; clear: the object lives in the slot itself.
struct Function_1413AA030
{
    unsigned long long nValue;              // 0x00

    __forceinline Sender_1413AA030* Get() { return (*(const unsigned char*)&nValue & 1) ? (Sender_1413AA030*)(nValue & ~1ull) : (Sender_1413AA030*)this; }
    __forceinline void operator()(const unsigned char* pData, unsigned long long nSize) { Get()->Invoke(pData, nSize); }
};

// 0x00000001413AA030
void sub_00000001413AA030(const Mask_1413AA030* pMask, unsigned char nOpcode, const unsigned char* pPayload, unsigned long long nSize, Function_1413AA030* pSend)
{
    unsigned long long nExtra = 0;
    if (nSize > 125)
        nExtra = nSize <= 0xFFFF ? 2 : 8;
    Vector_140105660 tFrame;
    unsigned char* pHeld = nullptr;
    unsigned long long nHeld = 0;
    unsigned long long nHeldCapacity = 0;
    const unsigned char nFirst = (unsigned char)((nOpcode & 0xF) | 0x80);
    tFrame.PushBack((unsigned char)nFirst, nFirst, pHeld, nHeld, nHeldCapacity);
    const unsigned char nMaskBit = pMask->bMasked ? 0x80 : 0;
    const unsigned char nSecond = (unsigned char)((nSize <= 125 ? (unsigned char)nSize : (unsigned char)((nSize > 0xFFFF) + 0x7E)) | nMaskBit);
    tFrame.PushBack((unsigned char)nSecond, nSecond, pHeld, nHeld, nHeldCapacity);
    if (nExtra == 2)
    {
        unsigned short n = (unsigned short)nSize;
        unsigned char aLength[2];
        aLength[1] = (unsigned char)n;
        aLength[0] = (unsigned char)(n >> 8);
        tFrame.Insert(pHeld + nHeld, aLength, aLength + 2);
        pHeld = tFrame.pData;
    }
    else if (nExtra == 8)
    {
        unsigned long long n = nSize;
        unsigned char aLength[8];
        aLength[7] = (unsigned char)n;
        n >>= 8;
        aLength[6] = (unsigned char)n;
        n >>= 8;
        aLength[5] = (unsigned char)n;
        n >>= 8;
        aLength[4] = (unsigned char)n;
        n >>= 8;
        aLength[3] = (unsigned char)n;
        n >>= 8;
        aLength[2] = (unsigned char)n;
        n >>= 8;
        aLength[1] = (unsigned char)n;
        n >>= 8;
        aLength[0] = (unsigned char)n;
        tFrame.Insert(pHeld + nHeld, aLength, aLength + 8);
        pHeld = tFrame.pData;
    }
    if (pMask->bMasked)
    {
        tFrame.Insert(pHeld + tFrame.nSize, pMask->aKey, pMask->aKey + 4);
        const unsigned long long nHeader = tFrame.nSize;
        tFrame.InsertCopied(tFrame.pData + tFrame.nSize, pPayload, pPayload + nSize);
        pHeld = tFrame.pData;
        unsigned char* const pMasked = pHeld + nHeader;
        unsigned long long nKey = 0;
        for (unsigned long long i = 0; i < nSize; ++i)
        {
            pMasked[i] ^= pMask->aKey[nKey];
            nKey = nKey == 3 ? 0 : nKey + 1;
        }
        (*pSend)(pHeld, tFrame.nSize);
    }
    else
    {
        (*pSend)(pHeld, tFrame.nSize);
        if (nSize != 0)
            (*pSend)(pPayload, nSize);
    }
}
