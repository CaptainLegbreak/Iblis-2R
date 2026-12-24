// Queues a request keyed by a handle with the given options.
struct Key_1409BDF00
{
    void* pHandle;
    unsigned long long nVersion;
};

struct Options_1409BDF00
{
    bool bKind;
    bool bFirst;
    bool bSecond;
    int nIndex;
};

struct OverrideRecord_1409ED820
{
    Key_1409BDF00 tKey;
    Options_1409BDF00 tOptions;
};

inline OverrideRecord_1409ED820 MakeRequest(void* pHandle, bool bKind, bool bFirst, bool bSecond)
{
    OverrideRecord_1409ED820 tRequest;
    tRequest.tKey.pHandle = pHandle;
    tRequest.tKey.nVersion = 0;
    tRequest.tOptions.bKind = bKind;
    tRequest.tOptions.bFirst = bFirst;
    tRequest.tOptions.bSecond = bSecond;
    tRequest.tOptions.nIndex = -1;
    return tRequest;
}

class Queue_1409BDF00
{
public:
    char aPad0[0x18];
};

struct Queue_1409BDE50;
void sub_00000001409ED820(Queue_1409BDE50* pVector, const OverrideRecord_1409ED820* pChange);   // 0x00000001409ED820

class Owner_1409BDF00
{
public:
    void Enqueue(void* pHandle, bool bFirst, bool bSecond);

    char aPad0[0x18];
    Queue_1409BDF00 tQueue;
};

// 0x00000001409BDF00
void Owner_1409BDF00::Enqueue(void* pHandle, bool bFirst, bool bSecond)
{
    OverrideRecord_1409ED820 tRequest = MakeRequest(pHandle, true, bFirst, bSecond);
    sub_00000001409ED820((Queue_1409BDE50*)&tQueue, &tRequest);
}
