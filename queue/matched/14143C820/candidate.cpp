// SSL stream: drives the handshake one step. When the engine reports the handshake done, logs it and runs the
// stream's verify check with a callback bound to this stream; while it is in progress, lets the engine consume the
// request and steps again when it moved any data; an engine error ends with code 3, 4 or 5.
struct Tagged_000000014143BBC0
{
    unsigned long long nValue;
};
void sub_000000014143BBC0(Tagged_000000014143BBC0* pThis);   // 0x000000014143BBC0
struct Filter_14143F280;
void sub_000000014143F280(Filter_14143F280* pSsl, int nLevel, const char* szMessage);   // 0x000000014143F280

struct ICallable_14143C820
{
    virtual void Destroy(int nFlags);
};

extern void* g_0000000141812E78[];   // 0x0000000141812E78

struct Stream_14143C820;

// A function object: the callable lives inline, or on the heap when the low bit of the first word is set.
struct Callable_14143C820
{
    void** pVtbl;                           // 0x00
    Stream_14143C820* pStream;              // 0x08
};

struct Function_14143C3F0
{
    alignas(8) char aStorage[0x28];

    __forceinline unsigned long long& Word() { return *reinterpret_cast<unsigned long long*>(aStorage); }

    __forceinline Function_14143C3F0(Stream_14143C820* pStream_)
    {
        Callable_14143C820* pCallable = reinterpret_cast<Callable_14143C820*>(aStorage);
        pCallable->pVtbl = g_0000000141812E78;
        pCallable->pStream = pStream_;
    }
    __forceinline ~Function_14143C3F0()
    {
        ICallable_14143C820* pObject = (*reinterpret_cast<const unsigned char*>(this) & 1) ? (ICallable_14143C820*)(Word() & ~1ull) : (ICallable_14143C820*)this;
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014143BBC0((Tagged_000000014143BBC0*)this);
        }
    }
};

struct Context_14143C4B0;
int sub_000000014143C3F0(Context_14143C4B0* pThis, Function_14143C3F0* pCallback);   // 0x000000014143C3F0

struct Request_14143C820
{
    char* pIn;                      // 0x00
    unsigned long long nInSize;     // 0x08
    char* pOut;                     // 0x10
    unsigned long long nOutSize;    // 0x18
    unsigned long long nInUsed;     // 0x20
    unsigned long long nOutUsed;    // 0x28
};

struct Result_14143C820
{
    bool bDone;                     // 0x00
    int nCode;                      // 0x04

    Result_14143C820() : bDone(false), nCode(0) {}
};

struct Engine_14143C820
{
    virtual void vf00(); virtual void vf08(); virtual void vf10(); virtual void vf18(); virtual void vf20();
    virtual int Step(Request_14143C820* pRequest);   // 0x28
    virtual void vf30(); virtual void vf38();
    virtual int GetState();                         // 0x40
};

struct Stream_14143C820
{
    void* pVtbl;                    // 0x00
    Engine_14143C820* pEngine;      // 0x08

    Result_14143C820 Handshake(Request_14143C820* pRequest);
};

// 0x000000014143C820
Result_14143C820 Stream_14143C820::Handshake(Request_14143C820* pRequest)
{
    Result_14143C820 tResult;
    switch (pEngine->GetState())
    {
    case 0:
    {
        sub_000000014143F280((Filter_14143F280*)pEngine, 1, "Finished SSL Handshake");
        tResult.bDone = true;
        int nCode;
        {
            Function_14143C3F0 fnCheck(this);
            nCode = sub_000000014143C3F0((Context_14143C4B0*)this, &fnCheck);
        }
        tResult.nCode = nCode;
        break;
    }
    case 1:
    {
        unsigned long long nInUsed = pRequest->nInUsed;
        unsigned long long nOutUsed = pRequest->nOutUsed;
        switch (pEngine->Step(pRequest))
        {
        case 2:
            tResult.nCode = 3;
            tResult.bDone = true;
            break;
        case 3:
            tResult.nCode = 4;
            tResult.bDone = true;
            break;
        case 4:
            tResult.nCode = 5;
            tResult.bDone = true;
            break;
        }
        if (nInUsed != pRequest->nInUsed || nOutUsed != pRequest->nOutUsed)
            return Handshake(pRequest);
        break;
    }
    case 2:
        tResult.bDone = true;
        tResult.nCode = 5;
        break;
    }
    return tResult;
}
