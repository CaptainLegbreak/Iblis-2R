#include <string.h>

struct Buffers_14143C150
{
    void* pOut;                                 // 0x00
    unsigned long long nOut;                    // 0x08
    const void* pIn;                            // 0x10
    unsigned long long nIn;                     // 0x18
    unsigned long long nWritten;                // 0x20
    unsigned long long nRead;                   // 0x28
};

struct Codec_14143C150
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual bool Process(Buffers_14143C150* pBuffers, int nFlags, unsigned long long* pExtra);   // slot 3
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual int GetState();                     // slot 8
    virtual void Slot9();
    virtual void Slot10();
    virtual bool IsDone();                      // slot 11
};

struct Buffer_14143C150
{
    char* pData;                                // 0x00
    unsigned long long nCapacity;               // 0x08
    unsigned long long n10;                     // 0x10
    unsigned long long nSize;                   // 0x18
    unsigned long long nRead;                   // 0x20

    void Read(unsigned long long n) { nRead += n; }
    void Write(unsigned long long n) { nSize += n; }
    void Read2(unsigned long long n) { nRead += n; Compact(); }
    void Compact()
    {
        memcpy(pData, pData + nRead, nSize - nRead);
        nSize -= nRead;
        nRead = 0;
    }
};

struct Stream_14143C150
{
    void* pVtbl;                                // 0x00
    Codec_14143C150* pCodec;                    // 0x08
    char pad10[0x58];
    Buffer_14143C150 tIn;                       // 0x68
    Buffer_14143C150 tOut;                      // 0x90

    void Consume(unsigned long long nBytes);
};

// Drops the input bytes already used, then lets the codec turn the rest into output.
// 0x000000014143C150
void Stream_14143C150::Consume(unsigned long long nBytes)
{
    tIn.Read(nBytes);
    tIn.Compact();
    if (pCodec->GetState() == 1)
        return;
    Buffers_14143C150 tBuffers;
    tBuffers.pOut = tOut.pData + tOut.nRead;
    tBuffers.nOut = tOut.nSize - tOut.nRead;
    tBuffers.pIn = tIn.pData + tIn.nSize;
    tBuffers.nIn = tIn.nCapacity - tIn.nSize;
    tBuffers.nWritten = 0;
    tBuffers.nRead = 0;
    unsigned long long nExtra = 0;
    if (!pCodec->Process(&tBuffers, 0, &nExtra))
        return;
    tOut.Read(tBuffers.nWritten);
    tIn.Write(tBuffers.nRead);
    if (!pCodec->IsDone())
        tOut.Compact();
}
