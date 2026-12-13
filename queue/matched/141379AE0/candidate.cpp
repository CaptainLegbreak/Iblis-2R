class Queue_141379AE0
{
public:
    void sub_00000001404D4910();   // 0x00000001404D4910
};

class Sink_141379AE0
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

struct Host_141379AE0
{
    char pad000[0x210];         // 0x000
    Sink_141379AE0 sink;        // 0x210
    char pad218[0x1C8];         // 0x218
    Queue_141379AE0 queue;      // 0x3E0
};

class Handler_141379AE0
{
public:
    void* pVtbl;                // 0x00
    Host_141379AE0* pHost;      // 0x08

    void sub_0000000141379AE0(void** ppPayload);
};

// Flushes the host queue, then posts the payload with tag (1, 6).
// 0x0000000141379AE0
void Handler_141379AE0::sub_0000000141379AE0(void** ppPayload)
{
    pHost->queue.sub_00000001404D4910();
    pHost->sink.Post(0x600000001ull, *ppPayload);
}
