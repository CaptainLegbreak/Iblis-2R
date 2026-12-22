typedef unsigned long long U64;

struct Found_1404F14E0
{
    void* p;
    void* p08;
    void* p10;
};

struct Key_1404F14E0;
struct Table_1404F14E0
{
    Found_1404F14E0 Find(const Key_1404F14E0& tKey);   // 0x00000001404F14E0
};

struct Session_141337C30
{
    char pad000[0xB0];
    Table_1404F14E0 tTable;                 // 0xB0
};

struct Invoker_141337C30
{
    virtual void Destroy();
    virtual bool Invoke(const char*& pData, U64& nBytes);
};

struct Handler_141337C30
{
    U64 nWord;
    Invoker_141337C30* Get()
    {
        if (nWord & 1)
            return (Invoker_141337C30*)(nWord & ~1ull);
        return (Invoker_141337C30*)this;
    }
    bool IsHeap() const { return (unsigned char)nWord & 1; }
    Invoker_141337C30* Object() { return IsHeap() ? (Invoker_141337C30*)(nWord & ~1ull) : (Invoker_141337C30*)this; }
    bool Call(const char* pData, U64 nBytes) { return Object()->Invoke(pData, nBytes); }
};

struct Buffer_14005F130
{
    void Append(const char* pData, U64 nBytes);   // 0x000000014005F130
};

struct Request_141337C30
{
    Session_141337C30* pSession;            // 0x00
    char pad008[0x30 - 0x08];
    Handler_141337C30 tHandler;             // 0x30
    char pad038[0x1E8 - 0x38];
    Key_1404F14E0* pKeyStart;               // 0x1E8 (the key lives here)
    char pad1F0[0x208 - 0x1F0];
    Buffer_14005F130 tBody;                 // 0x208
};

// 0x0000000141337C30
U64 sub_0000000141337C30(const char* pData, U64 nSize, U64 nCount, Request_141337C30* pRequest)
{
    if (!pRequest)
        return 0;
    Session_141337C30* pSession = pRequest->pSession;
    const Key_1404F14E0& tKey = *(const Key_1404F14E0*)&pRequest->pKeyStart;
    Found_1404F14E0 tFirst = pSession->tTable.Find(tKey);
    if (tFirst.p)
        return 0;
    U64 nBytes = nSize * nCount;
    Found_1404F14E0 tSecond = pSession->tTable.Find(tKey);
    if (tSecond.p)
        return 0;
    if (pRequest->tHandler.Object() && !pRequest->tHandler.Call(pData, nBytes))
        return 0;
    if (nBytes)
        pRequest->tBody.Append(pData, nBytes);
    return nBytes;
}
