// Queues a request keyed by a handle with the given kind, flags and index.
struct Key_140A30A60
{
    void* pHandle;
    unsigned long long nVersion;
};

struct Options_140A30A60
{
    unsigned char bKind;
    bool bFirst;
    bool bSecond;
    int nIndex;
};

struct OverrideRecord_140A60560
{
    Key_140A30A60 tKey;
    Options_140A30A60 tOptions;
};

inline OverrideRecord_140A60560 MakeRequest(void* pHandle, unsigned char bKind, bool bFirst, bool bSecond, int nIndex)
{
    OverrideRecord_140A60560 tRequest;
    tRequest.tKey.pHandle = pHandle;
    tRequest.tKey.nVersion = 0;
    tRequest.tOptions.bKind = bKind;
    tRequest.tOptions.bFirst = bFirst;
    tRequest.tOptions.bSecond = bSecond;
    tRequest.tOptions.nIndex = nIndex;
    return tRequest;
}

class Queue_140A30A60
{
public:
    char aPad0[0x18];
};

void sub_0000000140A60560(Queue_140A30A60* pVector, const OverrideRecord_140A60560* pChange);   // 0x0000000140A60560

class Owner_140A30C10
{
public:
    void Enqueue(void* pHandle, bool bFirst, bool bSecond, int nIndex);

    char aPad0[0x18];
    Queue_140A30A60 tQueue;
};

// 0x0000000140A30C10
void Owner_140A30C10::Enqueue(void* pHandle, bool bFirst, bool bSecond, int nIndex)
{
    OverrideRecord_140A60560 tRequest = MakeRequest(pHandle, 6, bFirst, bSecond, nIndex);
    sub_0000000140A60560(&tQueue, &tRequest);
}
