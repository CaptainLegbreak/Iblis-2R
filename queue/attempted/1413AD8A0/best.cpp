#include <string.h>

struct Source_1413AD8A0
{
    virtual void vf00(); virtual void vf08(); virtual void vf10(); virtual void vf18();
    virtual void vf20(); virtual void vf28(); virtual void vf30(); virtual void vf38();
    virtual void vf40(); virtual void vf48(); virtual void vf50();
    virtual bool vf58();            // 0x58
};

struct Request_1413AD990
{
    char* pIn;                      // 0x00
    unsigned long long nInSize;     // 0x08
    char* pOut;                     // 0x10
    unsigned long long nOutSize;    // 0x18
    unsigned long long nInUsed;     // 0x20
    unsigned long long nOutUsed;    // 0x28
};

struct Result_1413AD990
{
    bool bDone;                     // 0x00
    int nCode;                      // 0x04
};

struct Stream_1413AD8A0
{
    void* pVtbl;                    // 0x00
    Source_1413AD8A0* pSource;      // 0x08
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

    void sub_00000001413AD8A0();
    void sub_00000001413AD990(Result_1413AD990* pResult, Request_1413AD990* pRequest); // 0x1413AD990
    void sub_00000001413ADAF0(int nCode); // 0x1413ADAF0
};


// 0x1413AD8A0
void Stream_1413AD8A0::sub_00000001413AD8A0()
{
    Stream_1413AD8A0* pStream = this;
    Request_1413AD990 tRequest;
    tRequest.pIn = pStream->pIn + pStream->nInPos;
    tRequest.nInSize = pStream->nInSize - pStream->nInPos;
    tRequest.pOut = pStream->pOut + pStream->nOutPos;
    tRequest.nOutSize = pStream->nOutSize - pStream->nOutPos;
    tRequest.nInUsed = 0;
    tRequest.nOutUsed = 0;
    Result_1413AD990 tResult;
    pStream->sub_00000001413AD990(&tResult, &tRequest);
    pStream->nInPos += tRequest.nInUsed;
    pStream->nOutPos += tRequest.nOutUsed;
    if (!pStream->pSource->vf58()) {
        memcpy(pStream->pIn, pStream->pIn + pStream->nInPos, pStream->nInSize - pStream->nInPos);
        pStream->nInSize -= pStream->nInPos;
        pStream->nInPos = 0;
    }
    if (tResult.bDone)
        pStream->sub_00000001413ADAF0(tResult.nCode);
}
