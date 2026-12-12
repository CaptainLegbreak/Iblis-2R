// True once the stream's current position (its ninth virtual) has reached the request's end offset.

struct sub_0000000140A2B2B0_Stream
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual unsigned long long GetPosition();
};

struct sub_0000000140A2B2B0_Request
{
    void* pUnk0x00;                                  // +0x00
    sub_0000000140A2B2B0_Stream* pStream;            // +0x08
    void* pUnk0x10;                                  // +0x10
    unsigned long long nEnd;                         // +0x18
};

class sub_0000000140A2B2B0_Reader
{
public:
    bool IsDone(sub_0000000140A2B2B0_Request* pRequest);
};

// 0x0000000140A2B2B0
bool sub_0000000140A2B2B0_Reader::IsDone(sub_0000000140A2B2B0_Request* pRequest)
{
    return pRequest->pStream->GetPosition() >= pRequest->nEnd;
}
