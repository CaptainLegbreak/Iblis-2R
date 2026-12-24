extern "C" __declspec(dllimport) int __stdcall QueryPerformanceFrequency(long long* lpFrequency);
extern "C" __declspec(dllimport) void* __stdcall CreateEventA(void* lpEventAttributes, int bManualReset, int bInitialState, const char* lpName);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
extern "C" __declspec(dllimport) void* __stdcall CreateThread(void* lpThreadAttributes, unsigned long long dwStackSize,
                                                              unsigned long (__stdcall* lpStartAddress)(void*), void* lpParameter,
                                                              unsigned long dwCreationFlags, unsigned long* lpThreadId);

#define INVALID_HANDLE_VALUE_1409AC0B0 ((void*)(long long)-1)

// HRESULT_FROM_WIN32 (winerror.h, inline form)
static __forceinline long HRESULT_FROM_WIN32_1409AC0B0(unsigned long x)
{
    return (long)x <= 0 ? (long)x : (long)(((x) & 0x0000FFFF) | (7 << 16) | 0x80000000);
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

#include <new>

// An array from the allocator with its count in front of it
template <class T>
inline T* NewArray_1409AC0B0(IAllocator_415AEB00* pAllocator, unsigned long long nCount)
{
    unsigned long long* pBlock = (unsigned long long*)pAllocator->Allocate(sizeof(unsigned long long) + nCount * sizeof(T), 8);
    if (!pBlock)
        return nullptr;
    *pBlock = nCount;
    T* pArray = (T*)(pBlock + 1);
    T* pItem = pArray;
    for (unsigned long long n = nCount; n; --n, ++pItem)
        new (pItem) T();
    return pArray;
}

// two interface ids and the object's description
extern const char g_000000014167A8A8[];   // 0x000000014167A8A8
extern const char g_000000014167ACA0[];   // 0x000000014167ACA0
extern const char g_0000000141678CD8[];   // 0x0000000141678CD8

// The interface the worker is handed, as far as it is used here
struct Interface_1409AC0B0
{
    virtual long QueryInterface(const void* pId, void** ppObject);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
    virtual void Slot03(); virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11(); virtual void Slot12();
    virtual void Slot13(); virtual void Slot14(); virtual void Slot15(); virtual void Slot16(); virtual void Slot17();
    virtual void Slot18(); virtual void Slot19(); virtual void Slot20(); virtual void Slot21(); virtual void Slot22();
    virtual void Slot23(); virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27();
    virtual void Slot28(); virtual void Slot29(); virtual void Slot30(); virtual void Slot31(); virtual void Slot32();
    virtual void Slot33(); virtual void Slot34(); virtual void Slot35();
    virtual long Create(int nFirst, int nSecond, const void* pDesc, void** ppObject);   // 0x120
};

// One of the worker's four slots: three empty pointers and the allocator it frees through
struct Slot_1409AC0B0
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
    void* pThird;                           // 0x10
    IAllocator_415AEB00* pAllocator;        // 0x18

    Slot_1409AC0B0() : pFirst(nullptr), pSecond(nullptr), pThird(nullptr), pAllocator(nullptr) {}
};

struct Worker_1409AC0B0;
unsigned long __stdcall sub_00000001409ACB50(void* pParameter);   // 0x00000001409ACB50
// iblis: differs the thread procedure, taken as CreateThread's LPTHREAD_START_ROUTINE (its parameter is this worker)

struct Worker_1409AC0B0
{
    unsigned long long nSlots;              // 0x000
    Slot_1409AC0B0* pSlots;                 // 0x008
    void* hWake;                            // 0x010 (manual reset)
    void* hThread;                          // 0x018
    char pad020[0x78 - 0x20];
    void* pObject;                          // 0x078
    unsigned long long nMissing;            // 0x080
    char pad088[0xB0 - 0x88];
    void* hEventA;                          // 0x0B0
    void* hEventB;                          // 0x0B8
    IAllocator_415AEB00* pAllocator;        // 0x0C0
    Interface_1409AC0B0* pInterface;        // 0x0C8
    void* pFirstExtension;                  // 0x0D0
    void* pSecondExtension;                 // 0x0D8
    int nState;                             // 0x0E0
    char pad0E4[0xE8 - 0xE4];
    void* pUser;                            // 0x0E8
    char pad0F0[0x174 - 0xF0];
    float fFirstSeconds;                    // 0x174
    unsigned long long nFirstTicks;         // 0x178
    float fSecondSeconds;                   // 0x180
    char pad184[0x188 - 0x184];
    unsigned long long nSecondTicks;        // 0x188
    char pad190[0x194 - 0x190];
    int nMode;                              // 0x194

    long Init(IAllocator_415AEB00* pNewAllocator, Interface_1409AC0B0* pNewInterface, void* pUnused, void* pNewUser);
};

// Sets the worker up: the two optional extensions, four slots, tick counts from the timer frequency, the object
// from its interface, three events, and (with neither extension) the thread.
// 0x00000001409AC0B0
long Worker_1409AC0B0::Init(IAllocator_415AEB00* pNewAllocator, Interface_1409AC0B0* pNewInterface, void* pUnused, void* pNewUser)
{
    pAllocator = pNewAllocator;
    pInterface = pNewInterface;
    pUser = pNewUser;
    nState = 0;
    nMode = 3;
    if (pInterface->QueryInterface(g_000000014167A8A8, &pFirstExtension) < 0)
        ++nMissing;
    pInterface->QueryInterface(g_000000014167ACA0, &pSecondExtension);
    if (pSecondExtension && !pFirstExtension)
        return (long)0x80004002;

    nSlots = 4;
    pSlots = NewArray_1409AC0B0<Slot_1409AC0B0>(pAllocator, nSlots);
    if (!pSlots)
        return (long)0x8007000E;
    for (int i = 0; i < nSlots; ++i)
        pSlots[i].pAllocator = pAllocator;

    long long nFrequency;
    QueryPerformanceFrequency(&nFrequency);
    const float fFrequency = (float)nFrequency;
    nFirstTicks = (unsigned long long)(fFrequency * fFirstSeconds);
    nSecondTicks = (unsigned long long)(fFrequency * fSecondSeconds);

    long hResult = pInterface->Create(0, 0, g_0000000141678CD8, &pObject);
    if (hResult >= 0)
    {
        hEventA = CreateEventA(nullptr, 0, 0, nullptr);
        if (hEventA == INVALID_HANDLE_VALUE_1409AC0B0)
            hResult = HRESULT_FROM_WIN32_1409AC0B0(GetLastError());
    }
    if (hResult >= 0)
    {
        hEventB = CreateEventA(nullptr, 0, 0, nullptr);
        if (hEventB == INVALID_HANDLE_VALUE_1409AC0B0)
            hResult = HRESULT_FROM_WIN32_1409AC0B0(GetLastError());
    }
    if (hResult >= 0)
    {
        hWake = CreateEventA(nullptr, 1, 0, nullptr);
        if (hWake == INVALID_HANDLE_VALUE_1409AC0B0)
            hResult = HRESULT_FROM_WIN32_1409AC0B0(GetLastError());
    }
    if (hResult >= 0 && !pFirstExtension && !pSecondExtension)
    {
        hThread = CreateThread(nullptr, 0, sub_00000001409ACB50, this, 0, nullptr);
        if (hThread == INVALID_HANDLE_VALUE_1409AC0B0)
            hResult = HRESULT_FROM_WIN32_1409AC0B0(GetLastError());
    }
    return hResult;
}
