struct StreamSink_1413AD410
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10(char* pData, unsigned long long nCount, unsigned long long nRemain);
};

// non-original: aggregate preserves load and arithmetic order before the virtual tail call
struct Args_1413AD410
{
    StreamSink_1413AD410* pSink;
    unsigned long long nRemain;
    char* pData;
    unsigned long long nCount;
};

struct Stream_1413AD410
{
    void* pVtbl;
    StreamSink_1413AD410* pSink;
    char _pad10[0x90 - 0x10];
    char* pBase;
    unsigned long long nEnd;
    unsigned long long nUnkA0;
    unsigned long long nPos;
    unsigned long long nSkip;

    void Flush();
};

// 0x00000001413AD410
void Stream_1413AD410::Flush()
{
    Args_1413AD410 a = { pSink, nEnd - nPos, pBase + nSkip, nPos - nSkip };
    a.pSink->Slot10(a.pData, a.nCount, a.nRemain);
}
