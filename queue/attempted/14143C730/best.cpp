#include <string.h>

struct Source_14143C730
{
    virtual void vf00(); virtual void vf08(); virtual void vf10(); virtual void vf18();
    virtual void vf20(); virtual void vf28(); virtual void vf30(); virtual void vf38();
    virtual void vf40(); virtual void vf48(); virtual void vf50();
    virtual bool vf58();            // 0x58
};

struct Request_14143C820
{
    char* pIn;                      // 0x00
    unsigned long long nInSize;     // 0x08
    char* pOut;                     // 0x10
    unsigned long long nOutSize;    // 0x18
    unsigned long long nInUsed;     // 0x20
    unsigned long long nOutUsed;    // 0x28
};

struct Result_14143C820
{
    bool bDone;                     // 0x00
    int nCode;                      // 0x04
};

struct Stream_14143C730
{
    void* pVtbl;                    // 0x00
    Source_14143C730* pSource;      // 0x08
    char unk0x10[0x58];
    char* pOut;                     // 0x68
    unsigned long long nOutSize;    // 0x70
    char unk0x78[8];
    unsigned long long nOutPos;     // 0x80
    char unk0x88[8];
    char* pIn;                      // 0x90
    char unk0x98[0x10];
    unsigned long long nInSize;     // 0xA8
    unsigned long long nInPos;      // 0xB0

    void sub_000000014143C730();
    void sub_000000014143C820(Result_14143C820* pResult, Request_14143C820* pRequest); // 0x14143C820
    void sub_000000014143C980(int nCode); // 0x14143C980
};


// 0x14143C730
void Stream_14143C730::sub_000000014143C730()
{
    Stream_14143C730* pStream = this;
    Request_14143C820 tRequest;
    tRequest.pIn = pStream->pIn + pStream->nInPos;
    tRequest.nInSize = pStream->nInSize - pStream->nInPos;
    tRequest.pOut = pStream->pOut + pStream->nOutPos;
    tRequest.nOutSize = pStream->nOutSize - pStream->nOutPos;
    tRequest.nInUsed = 0;
    tRequest.nOutUsed = 0;
    Result_14143C820 tResult;
    pStream->sub_000000014143C820(&tResult, &tRequest);
    pStream->nInPos += tRequest.nInUsed;
    pStream->nOutPos += tRequest.nOutUsed;
    if (!pStream->pSource->vf58()) {
        memcpy(pStream->pIn, pStream->pIn + pStream->nInPos, pStream->nInSize - pStream->nInPos);
        pStream->nInSize -= pStream->nInPos;
        pStream->nInPos = 0;
    }
    if (tResult.bDone)
        pStream->sub_000000014143C980(tResult.nCode);
}
