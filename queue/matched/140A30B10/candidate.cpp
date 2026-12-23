// Queues a request keyed by a handle with the given options.
struct Key_140A30B10
{
    void* pHandle;
    unsigned long long nVersion;
};

struct Options_140A30B10
{
    bool bKind;
    bool bFirst;
    bool bSecond;
    int nIndex;
};

struct OverrideRecord_140A60560
{
    Key_140A30B10 tKey;
    Options_140A30B10 tOptions;
};

inline OverrideRecord_140A60560 MakeRequest(void* pHandle, bool bKind, bool bFirst, bool bSecond)
{
    OverrideRecord_140A60560 tRequest;
    tRequest.tKey.pHandle = pHandle;
    tRequest.tKey.nVersion = 0;
    tRequest.tOptions.bKind = bKind;
    tRequest.tOptions.bFirst = bFirst;
    tRequest.tOptions.bSecond = bSecond;
    tRequest.tOptions.nIndex = -1;
    return tRequest;
}

class Queue_140A30B10
{
public:
    char aPad0[0x18];
};

struct Queue_140A30A60;
void sub_0000000140A60560(Queue_140A30A60* pVector, const OverrideRecord_140A60560* pChange);   // 0x0000000140A60560

class Owner_140A30B10
{
public:
    void Enqueue(void* pHandle, bool bFirst, bool bSecond);

    char aPad0[0x18];
    Queue_140A30B10 tQueue;
};

// 0x0000000140A30B10
void Owner_140A30B10::Enqueue(void* pHandle, bool bFirst, bool bSecond)
{
    OverrideRecord_140A60560 tRequest = MakeRequest(pHandle, true, bFirst, bSecond);
    sub_0000000140A60560((Queue_140A30A60*)&tQueue, &tRequest);
}
