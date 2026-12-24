class Queue_1412EB280
{
public:
    void sub_00000001404881F0();   // 0x00000001404881F0
};

class Sink_1412EB280
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void Post(unsigned long long nTag, void* pPayload);
};

struct Host_1412EB280
{
    char pad000[0x210];         // 0x000
    Sink_1412EB280 sink;        // 0x210
    char pad218[0x1D0];         // 0x218
    Queue_1412EB280 queue;      // 0x3E0
};

class Handler_1412EB280
{
public:
    void* pVtbl;                // 0x00
    Host_1412EB280* pHost;      // 0x08

    void sub_00000001412EB280(void** ppPayload);
};

// Flushes the host queue, then posts the payload with tag (1, 6).
// 0x00000001412EB280
void Handler_1412EB280::sub_00000001412EB280(void** ppPayload)
{
    pHost->queue.sub_00000001404881F0();
    pHost->sink.Post(0x600000001ull, *ppPayload);
}
