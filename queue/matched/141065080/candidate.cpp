#include <intrin.h>
// Finishes a file transfer: saves what was received (or takes the text that is already there) and tells the caller's callback.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct Text_141065080
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10: the top bit marks the local buffer
    char aBuffer[16];                       // 0x18

    __forceinline Text_141065080()
    {
        nSize = 0;
        pData = aBuffer;
        aBuffer[0] = 0;
        nCapacity = 0x800000000000000Full;
    }
    __forceinline Text_141065080(const Text_141065080& t) { sub_000000014005CDB0((String_1400357E0*)this, t.pData, t.nSize); }
    __forceinline ~Text_141065080()
    {
        if ((nCapacity & 0x8000000000000000ull) == 0)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
struct Progress_141065080
{
    unsigned long long nReceived;           // 0x00
    unsigned long long n08;                 // 0x08
    unsigned long long nTotal;              // 0x10
};
struct Result_141065080
{
    Text_141065080 tUrl;                    // 0x00
    Text_141065080 tPath;                   // 0x28
    unsigned long long nSize;               // 0x50
    unsigned long long nTotal;              // 0x58
    int nError;                             // 0x60
    int nTag;                               // 0x64
};
struct Callback_141065080
{
    virtual void Slot0();
    virtual void Invoke(const Result_141065080& tResult);
};
// Bit 0 set: the slot holds a heap pointer; clear: the object lives in the slot itself.
struct Function_141065080
{
    unsigned long long nValue;              // 0x00

    __forceinline Callback_141065080* Get() { return (*(const unsigned char*)&nValue & 1) ? (Callback_141065080*)(nValue & ~1ull) : (Callback_141065080*)this; }
    __forceinline void operator()(const Result_141065080& tResult) { Get()->Invoke(tResult); }
};
struct String2_141065080
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08

    __forceinline void SetSize(unsigned long long n) { pData[n] = 0; nSize = n; }
    __forceinline unsigned long long Size() const { return nSize; }
    __forceinline const char* Data() const { return pData; }
};
struct Stream_141065080
{
    char unk0x00[0x38];
    char* pBegin;                           // 0x38
    char* pEnd;                             // 0x40
    char unk0x48[8];
    String2_141065080 tText;                // 0x50
};
struct Request_141065080
{
    char* pUrl;                             // 0x00
    unsigned long long nUrl;                // 0x08
    char unk0x10[0x18];
    char* pPath;                            // 0x28
    unsigned long long nPath;               // 0x30
    char unk0x38[0x1C];
    int nTag;                               // 0x54
    Stream_141065080 tStream;               // 0x58
    char unk0xB8[0x40];
    Function_141065080 tCallback;           // 0xF8
};
void* sub_00000001410AF3D0(Stream_141065080* pStream, void* pUnused, Text_141065080* pOut);   // 0x00000001410AF3D0
bool sub_00000001410AEFC0(const char* szPath, const char* pData, unsigned long long nSize);   // 0x00000001410AEFC0
// iblis: differs the callers pass a text and its length here, both read from a string
__forceinline bool Save_141065080(const char* szPath, const String2_141065080& tText) { return sub_00000001410AEFC0(szPath, tText.pData, tText.nSize); }

// iblis: differs the callers pass a text and its length here, both read from a string

// 0x0000000141065080
void sub_0000000141065080(void* pUnused, int nError, const Progress_141065080* pProgress, Request_141065080* pRequest)
{
    const int nTag = pRequest->nTag;
    Result_141065080 tResult = { *(const Text_141065080*)&pRequest->pUrl, *(const Text_141065080*)&pRequest->pPath, pProgress->nReceived, pProgress->nTotal, 0, nTag };
    tResult.nError = nError;
    if (nError != 0)
    {
        pRequest->tCallback(tResult);
        return;
    }
    Text_141065080 tText;
    if (sub_00000001410AF3D0(&pRequest->tStream, nullptr, &tText))
    {
        if (!sub_00000001410AEFC0(pRequest->pPath, tText.pData, tText.nSize))
            nError = 0x36B3;
        tResult.nSize = tText.nSize;
    }
    else
    {
        const unsigned long long nReceived = pRequest->tStream.pEnd - pRequest->tStream.pBegin;
        if (nReceived > pRequest->tStream.tText.Size())
            pRequest->tStream.tText.SetSize(nReceived);
        
        if (!Save_141065080(pRequest->pPath, pRequest->tStream.tText))
            nError = 0x36B3;
    }
    tResult.nError = nError;
    pRequest->tCallback(tResult);
}
