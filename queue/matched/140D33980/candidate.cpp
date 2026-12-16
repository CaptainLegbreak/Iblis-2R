struct IAllocator141A87F18
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
extern void* g_000000014179DB60[];   // 0x000000014179DB60

void* sub_000000014066E350(void* pThis, void* pArg1, void* pArg2);   // 0x000000014066E350

struct Widget_140D33980
{
    void** pVtbl;               // 0x000
    char pad008[0x168 - 0x008];
    bool bFlag;                 // 0x168
    char pad169[7];
    void* pData;                // 0x170
    bool bA;                    // 0x178
    bool bB;                    // 0x179
    char pad17A[6];

    Widget_140D33980(void* pArg1, void* pArg2)
    {
        sub_000000014066E350(this, pArg1, pArg2);
        bFlag = false;
        pVtbl = g_000000014179DB60;
        pData = nullptr;
        bA = false;
        bB = false;
    }
};

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// Allocates a 0x180-byte widget from the UI allocator and constructs it.
// 0x0000000140D33980
Widget_140D33980* sub_0000000140D33980(void* pUnused, void* pArg1, void* pArg2)
{
    void* pMemory = ((IAllocator141A87F18*)g_0000000141A87F18)->Allocate(0x180, 4);
    return pMemory ? new (pMemory) Widget_140D33980(pArg1, pArg2) : nullptr;
}
