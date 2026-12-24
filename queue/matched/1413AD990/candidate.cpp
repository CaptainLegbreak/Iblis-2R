// SSL stream: drives the handshake one step. When the engine reports the handshake done, logs it and runs the
// stream's verify check with a callback bound to this stream; while it is in progress, lets the engine consume the
// request and steps again when it moved any data; an engine error ends with code 3, 4 or 5.
struct Tagged_00000001409D64F0
{
    unsigned long long nValue;
};
void sub_00000001409D64F0(Tagged_00000001409D64F0* pThis);   // 0x00000001409D64F0
struct Filter_1413B03F0;
void sub_00000001413B03F0(Filter_1413B03F0* pSsl, int nLevel, const char* szMessage);   // 0x00000001413B03F0

struct ICallable_1413AD990
{
    virtual void Destroy(int nFlags);
};

extern void* g_0000000141726058[];   // 0x0000000141726058

struct Stream_1413AD990;

// A function object: the callable lives inline, or on the heap when the low bit of the first word is set.
struct Callable_1413AD990
{
    void** pVtbl;                           // 0x00
    Stream_1413AD990* pStream;              // 0x08
};

struct Function_1413AD560
{
    alignas(8) char aStorage[0x28];

    __forceinline unsigned long long& Word() { return *reinterpret_cast<unsigned long long*>(aStorage); }

    __forceinline Function_1413AD560(Stream_1413AD990* pStream_)
    {
        Callable_1413AD990* pCallable = reinterpret_cast<Callable_1413AD990*>(aStorage);
        pCallable->pVtbl = g_0000000141726058;
        pCallable->pStream = pStream_;
    }
    __forceinline ~Function_1413AD560()
    {
        ICallable_1413AD990* pObject = (*reinterpret_cast<const unsigned char*>(this) & 1) ? (ICallable_1413AD990*)(Word() & ~1ull) : (ICallable_1413AD990*)this;
        if (pObject)
        {
            pObject->Destroy(0);
            sub_00000001409D64F0((Tagged_00000001409D64F0*)this);
        }
    }
};

struct Context_1413AD620;
int sub_00000001413AD560(Context_1413AD620* pThis, Function_1413AD560* pCallback);   // 0x00000001413AD560

struct Request_1413AD990
{
    char* pIn;                      // 0x00
    unsigned long long nInSize;     // 0x08
    char* pOut;                     // 0x10
    unsigned long long nOutSize;    // 0x18
    unsigned long long nInUsed;     // 0x20
    unsigned long long nOutUsed;    // 0x28
};

struct Result_1413AD990
{
    bool bDone;                     // 0x00
    int nCode;                      // 0x04

    Result_1413AD990() : bDone(false), nCode(0) {}
};

struct Engine_1413AD990
{
    virtual void vf00(); virtual void vf08(); virtual void vf10(); virtual void vf18(); virtual void vf20();
    virtual int Step(Request_1413AD990* pRequest);   // 0x28
    virtual void vf30(); virtual void vf38();
    virtual int GetState();                         // 0x40
};

struct Stream_1413AD990
{
    void* pVtbl;                    // 0x00
    Engine_1413AD990* pEngine;      // 0x08

    Result_1413AD990 Handshake(Request_1413AD990* pRequest);
};

// 0x00000001413AD990
Result_1413AD990 Stream_1413AD990::Handshake(Request_1413AD990* pRequest)
{
    Result_1413AD990 tResult;
    switch (pEngine->GetState())
    {
    case 0:
    {
        sub_00000001413B03F0((Filter_1413B03F0*)pEngine, 1, "Finished SSL Handshake");
        tResult.bDone = true;
        int nCode;
        {
            Function_1413AD560 fnCheck(this);
            nCode = sub_00000001413AD560((Context_1413AD620*)this, &fnCheck);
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
