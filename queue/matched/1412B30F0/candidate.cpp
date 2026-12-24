// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_1400357E0() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
    String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    String_1400357E0(const String_1400357E0& t) { sub_000000014005CDB0(this, t.pData, t.nSize); }
    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedCompareExchange)

class RefCount_00000001407D5F40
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

struct Callback_1412B30F0
{
    unsigned long long nValue;              // 0x00
    char aStorage[0x20];                    // 0x08
};
struct EmptyCallback_1412B30F0 : Callback_1412B30F0
{
    EmptyCallback_1412B30F0() : Callback_1412B30F0() { nValue = 1; }
    EmptyCallback_1412B30F0(const EmptyCallback_1412B30F0& t);
    ~EmptyCallback_1412B30F0() {}
};
extern int g_0000000141C48EF8;   // 0x0000000141C48EF8
struct Console_1412B30F0
{
    virtual void Slot0();
    virtual void Begin(const String_1400357E0& tTitle, const int* pColor, int nLines);
    virtual void Write(const String_1400357E0& tText);
    virtual void End();
    __forceinline void Print(const String_1400357E0& tText)
    {
        String_1400357E0 tTitle("Flush", 5);
        Begin(tTitle, &g_0000000141C48EF8, 1);
        Write(tText);
        End();
    }
};
struct Uploader_1412B30F0
{
    virtual void Slot0();
    virtual void Flush(EmptyCallback_1412B30F0 tDone);
    virtual bool IsFlushing();
};
struct SharedConsole_1412B30F0
{
    Console_1412B30F0* pObject;            // 0x00
    RefCount_00000001407D5F40* pRep;        // 0x08

    SharedConsole_1412B30F0(const SharedConsole_1412B30F0& t);
    ~SharedConsole_1412B30F0()
    {
        if (pRep)
            pRep->Release();
    }
};
struct Closure_1412B30F0
{
    Uploader_1412B30F0* pUploader;         // 0x00
};
// The console's command "flush": starts one unless one runs, and says so.
// 0x00000001412B30F0
void sub_00000001412B30F0(Closure_1412B30F0* pClosure, void*, void*, SharedConsole_1412B30F0 tConsole)
{
    if (pClosure->pUploader->IsFlushing())
    {
        tConsole.pObject->Print(String_1400357E0("Could not commence flush. Flush in progress", 43));
    }
    else
    {
        pClosure->pUploader->Flush(EmptyCallback_1412B30F0());
        tConsole.pObject->Print(String_1400357E0("Commencing flush", 16));
    }
}
