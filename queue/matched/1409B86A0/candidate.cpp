// True once the stream's current position (its ninth virtual) has reached the request's end offset.

struct sub_00000001409B86A0_Stream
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

struct sub_00000001409B86A0_Request
{
    void* pUnk0x00;                                  // +0x00
    sub_00000001409B86A0_Stream* pStream;            // +0x08
    void* pUnk0x10;                                  // +0x10
    unsigned long long nEnd;                         // +0x18
};

class sub_00000001409B86A0_Reader
{
public:
    bool IsDone(sub_00000001409B86A0_Request* pRequest);
};

// 0x00000001409B86A0
bool sub_00000001409B86A0_Reader::IsDone(sub_00000001409B86A0_Request* pRequest)
{
    return pRequest->pStream->GetPosition() >= pRequest->nEnd;
}
