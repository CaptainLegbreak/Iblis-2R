// iblis: eh:sc
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct SRWLOCK_0000000140B22060
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(SRWLOCK_0000000140B22060* pLock);

struct Lock_0000000140B22060
{
    SRWLOCK_0000000140B22060 tLock;
    Lock_0000000140B22060() { InitializeSRWLock(&tLock); }
};

struct Base_0000000140B22060
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    Base_0000000140B22060() : p00(nullptr), p08(nullptr) {}
};

struct Block_0000000140B22060
{
    unsigned int a[11];
};

struct Object_0000000140B22060 : Base_0000000140B22060
{
    Lock_0000000140B22060 tLockA;           // 0x10
    Lock_0000000140B22060 tLockB;           // 0x18
    int n20 = 1;                            // 0x20
    char szFirst[0x104] = "";               // 0x24
    void* p128 = nullptr;                   // 0x128
    void* p130 = nullptr;                   // 0x130
    Block_0000000140B22060 tBlock = {};     // 0x138
    void* p168 = nullptr;                   // 0x168
    void* p170 = nullptr;                   // 0x170
    void* p178 = nullptr;                   // 0x178
    void* p180 = nullptr;                   // 0x180
    void* p188 = nullptr;                   // 0x188
    char szSecond[0x104] = "";              // 0x190
    int n294 = 0;                           // 0x294
    void* p298 = nullptr;                   // 0x298
    void* p2A0 = nullptr;                   // 0x2A0
    void* p2A8 = nullptr;                   // 0x2A8
    void* p2B0 = nullptr;                   // 0x2B0
    void* p2B8 = nullptr;                   // 0x2B8
    void* p2C0 = nullptr;                   // 0x2C0
    void* p2C8 = nullptr;                   // 0x2C8
    void* p2D0 = nullptr;                   // 0x2D0
    void* p2D8 = nullptr;                   // 0x2D8
    void* p2E0 = nullptr;                   // 0x2E0

    static void* operator new(unsigned long long nSize) { return GetAllocator()->Allocate(nSize, 16); }
    static void operator delete(void* p) { GetAllocator()->Free(p); }
};

// Allocates and value-initialises the 0x2E8-byte object (two SRW locks, two path buffers, cleared fields).
// 0x0000000140B22060
Object_0000000140B22060* sub_0000000140B22060(void* pUnused)
{
    return new Object_0000000140B22060();
}
