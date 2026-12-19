extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_0000000141997548;   // 0x0000000141997548
typedef void* (*ReallocFunc)(void* pMemory, unsigned long long nSize);
extern ReallocFunc gpfn_00000001419975F8;   // 0x00000001419975F8

// libcurl's struct dynbuf.
struct DynBuf_140B80660
{
    char* pBuffer;                  // 0x00
    unsigned long long nLength;     // 0x08
    unsigned long long nAllocated;  // 0x10
    unsigned long long nTooBig;     // 0x18
};

inline void Curl_dyn_free_140B80660(DynBuf_140B80660* s)
{
    gpfn_0000000141997548(s->pBuffer);
    s->pBuffer = nullptr;
    s->nLength = s->nAllocated = 0;
}

// libcurl's dyn_nappend: appends len bytes and a terminating zero; 0 or 27 (out of memory).
// 0x140B80660
int sub_0000000140B80660(DynBuf_140B80660* s, const unsigned char* pMem, unsigned long long nLen)
{
    unsigned long long nIndex = s->nLength;
    unsigned long long a = s->nAllocated;
    unsigned long long nFit = nLen + nIndex + 1;

    if (nFit > s->nTooBig)
    {
        Curl_dyn_free_140B80660(s);
        return 27;
    }
    else if (!a)
    {
        if (nFit < 32)
            a = 32;
        else
            a = nFit;
    }
    else
    {
        while (a < nFit)
            a *= 2;
    }

    if (a != s->nAllocated)
    {
        void* p = gpfn_00000001419975F8(s->pBuffer, a);
        if (!p)
        {
            Curl_dyn_free_140B80660(s);
            return 27;
        }
        s->pBuffer = (char*)p;
        s->nAllocated = a;
    }

    if (nLen)
        memcpy(&s->pBuffer[nIndex], pMem, nLen);
    s->nLength = nIndex + nLen;
    s->pBuffer[s->nLength] = 0;
    return 0;
}
