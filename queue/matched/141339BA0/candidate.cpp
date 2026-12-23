// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_140035890() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
    String_140035890(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    String_140035890(const String_140035890& t) { sub_000000014005CDA0(this, t.pData, t.nSize); }
    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedCompareExchange)

class RefCount_0000000140847080
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C

    void AddWeak() { _InterlockedExchangeAdd(&nWeaks, 1); }
    void ReleaseWeak()
    {
        const long nLeft = _InterlockedExchangeAdd(&nWeaks, -1);
        if (nLeft - 1 == 0)
            DeleteThis();
    }
    void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            ReleaseWeak();
        }
    }
};

struct Callback_141339BA0
{
    unsigned long long nValue;              // 0x00
    char aStorage[0x20];                    // 0x08
};
struct EmptyCallback_141339BA0 : Callback_141339BA0
{
    EmptyCallback_141339BA0() : Callback_141339BA0() { nValue = 1; }
    EmptyCallback_141339BA0(const EmptyCallback_141339BA0& t);
    ~EmptyCallback_141339BA0() {}
};
extern int g_0000000141D380E8;   // 0x0000000141D380E8
struct Console_141339BA0
{
    virtual void Slot0();
    virtual void Begin(const String_140035890& tTitle, const int* pColor, int nLines);
    virtual void Write(const String_140035890& tText);
    virtual void End();
    __forceinline void Print(const String_140035890& tText)
    {
        String_140035890 tTitle("Flush", 5);
        Begin(tTitle, &g_0000000141D380E8, 1);
        Write(tText);
        End();
    }
};
struct Uploader_141339BA0
{
    virtual void Slot0();
    virtual void Flush(EmptyCallback_141339BA0 tDone);
    virtual bool IsFlushing();
};
struct SharedConsole_141339BA0
{
    Console_141339BA0* pObject;            // 0x00
    RefCount_0000000140847080* pRep;        // 0x08

    SharedConsole_141339BA0(const SharedConsole_141339BA0& t);
    ~SharedConsole_141339BA0()
    {
        if (pRep)
            pRep->Release();
    }
};
struct Closure_141339BA0
{
    Uploader_141339BA0* pUploader;         // 0x00
};
// The console's command "flush": starts one unless one runs, and says so.
// 0x0000000141339BA0
void sub_0000000141339BA0(Closure_141339BA0* pClosure, void*, void*, SharedConsole_141339BA0 tConsole)
{
    if (pClosure->pUploader->IsFlushing())
    {
        tConsole.pObject->Print(String_140035890("Could not commence flush. Flush in progress", 43));
    }
    else
    {
        pClosure->pUploader->Flush(EmptyCallback_141339BA0());
        tConsole.pObject->Print(String_140035890("Commencing flush", 16));
    }
}
