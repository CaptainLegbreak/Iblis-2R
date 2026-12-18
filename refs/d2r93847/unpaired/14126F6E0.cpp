// Reads one byte through the stream's slot 2 (buffer, size 1) and stores it zero-extended at +0x08. Written from the
// disassembly.

struct sub_000000014126F6E0_Stream;

struct sub_000000014126F6E0_StreamVTable
{
    void* aUnknown[2];
    void (*pfRead)(sub_000000014126F6E0_Stream* pThis, void* pBuffer, int nSize);   // +0x10
};

struct sub_000000014126F6E0_Stream
{
    const sub_000000014126F6E0_StreamVTable* pVTable;
};

struct sub_000000014126F6E0_Self
{
    char _unk0x00[0x8];
    int nValue;                                      // +0x08
};

// 0x000000014126F6E0
void sub_000000014126F6E0(sub_000000014126F6E0_Self* pSelf, sub_000000014126F6E0_Stream* pStream)
{
    unsigned char nByte;
    pStream->pVTable->pfRead(pStream, &nByte, 1);
    pSelf->nValue = nByte;
}
