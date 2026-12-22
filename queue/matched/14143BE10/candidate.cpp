#include <string.h>

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
// non-original: a load that keeps its place, as an atomic load does.
template<class T> __forceinline T Load_14143BE10(const T& value) { const T n = value; _ReadWriteBarrier(); return n; }
struct Buffers_14143BE10
{
    char* pIn;                              // 0x00
    unsigned long long nIn;                 // 0x08
    char* pOut;                             // 0x10
    unsigned long long nOut;                // 0x18
    unsigned long long nInUsed;             // 0x20
    unsigned long long nOutUsed;            // 0x28
};
struct Engine_14143BE10
{
    virtual void v00(); virtual void v01(); virtual void v02();
    virtual bool Process(Buffers_14143BE10* pBuffers, const char* pData, unsigned long long* pSize);   // +0x18
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual int State();                    // +0x40
    virtual void v09(); virtual void v0A();
    virtual bool KeepsInput();              // +0x58
};
struct Stream_14143BE10
{
    void* pVtbl;                            // 0x00
    Engine_14143BE10* pEngine;              // 0x08
    char pad10[0x58];
    char* pOutData;                         // 0x68
    unsigned long long nOutSize;            // 0x70
    char pad78[8];
    unsigned long long nOutPos;             // 0x80
    char pad88[8];
    char* pInData;                          // 0x90
    char pad98[0x10];
    unsigned long long nInSize;             // 0xA8
    unsigned long long nInPos;              // 0xB0

    bool sub_000000014143BE10(const char* pData, unsigned long long* pSize);
};

// 0x000000014143BE10
bool Stream_14143BE10::sub_000000014143BE10(const char* pData, unsigned long long* pSize)
{
    unsigned long long nTotal = *pSize;
    *pSize = 0;
    if (pEngine->State() == 2)
        return false;
    if (pEngine->State() != 1)
    {
        Buffers_14143BE10 tBuffers;
        tBuffers.pIn = pInData + nInPos;
        tBuffers.nIn = nInSize - nInPos;
        tBuffers.pOut = pOutData + nOutPos;
        tBuffers.nOut = nOutSize - nOutPos;
        tBuffers.nInUsed = 0;
        tBuffers.nOutUsed = 0;
        while (*pSize < nTotal)
        {
            unsigned long long nChunk = nTotal - *pSize;
            bool bMore = pEngine->Process(&tBuffers, pData + *pSize, &nChunk);
            *pSize += nChunk;
            if (!bMore)
                break;
        }
        nInPos += tBuffers.nInUsed;
        nOutPos += Load_14143BE10(tBuffers.nOutUsed);
        if (!pEngine->KeepsInput())
        {
            memcpy(pInData, pInData + nInPos, nInSize - nInPos);
            nInSize -= nInPos;
            nInPos = 0;
        }
    }
    return true;
}
