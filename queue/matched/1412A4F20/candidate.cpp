typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
} CRITICAL_SECTION;

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Lock_1412A3080
{
    CRITICAL_SECTION tSection;
};

struct Holder_00000001412A3100
{
    void** pData;                           // 0x00
    unsigned long long nCount;              // 0x08
};

Lock_1412A3080* sub_00000001412A3080();   // 0x00000001412A3080
Holder_00000001412A3100* sub_00000001412A3100();   // 0x00000001412A3100
void sub_00000001412A3FC0(void* a1, void* a2);   // 0x00000001412A3FC0

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Writer1402DD0C0;
void sub_00000001402DD0C0(Writer1402DD0C0* pWriter);   // 0x00000001402DD0C0

extern volatile long long g_0000000141DCE268;   // 0x0000000141DCE268
extern const char g_0000000141645B18[];   // 0x0000000141645B18
extern const char g_0000000141645A60[];   // 0x0000000141645A60

struct OwnedText_1412A4F20
{
    char* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    long long nCapacity;                    // 0x10 (negative: not owned)

    ~OwnedText_1412A4F20()
    {
        if (nCapacity >= 0)
        {
            char* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
};

struct Stream_1412A4F20
{
    char pad00[0x10];
    OwnedText_1412A4F20 tTextA;             // 0x10
    char pad28[0x38 - 0x28];
    OwnedText_1412A4F20 tTextB;             // 0x38
    char pad50[0x68 - 0x50];
    const int* pVbTable;                    // 0x68
    char tWriter[0xD8 - 0x70];              // 0x70
    const void* pVTableD8;                  // 0xD8
    char padE0[0xF0 - 0xE0];
    bool bRegistered;                       // 0xF0
};

// Destructor of a log stream: tells the innermost registered sink it is going away, then tears down its members.
// 0x00000001412A4F20
void sub_00000001412A4F20(Stream_1412A4F20* pStream)
{
    if (pStream->bRegistered)
    {
        if (g_0000000141DCE268 && g_0000000141DCE268 != GetCurrentThreadId())
        {
            Lock_1412A3080* pLock = sub_00000001412A3080();
            EnterCriticalSection(&pLock->tSection);
            Holder_00000001412A3100* pList = sub_00000001412A3100();
            if (pList->nCount)
                sub_00000001412A3FC0(pList->pData[pList->nCount - 1], pStream);
            LeaveCriticalSection(&pLock->tSection);
        }
        else
        {
            Holder_00000001412A3100* pList = sub_00000001412A3100();
            if (pList->nCount)
                sub_00000001412A3FC0(pList->pData[pList->nCount - 1], pStream);
        }
    }
    sub_00000001402DD0C0((Writer1402DD0C0*)pStream->tWriter);
    *(const void**)((char*)pStream + 0x68 + pStream->pVbTable[1]) = g_0000000141645B18;
    pStream->pVTableD8 = g_0000000141645A60;
    pStream->tTextB.~OwnedText_1412A4F20();
    pStream->tTextA.~OwnedText_1412A4F20();
}
