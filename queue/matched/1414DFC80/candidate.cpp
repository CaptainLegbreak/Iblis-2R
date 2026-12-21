typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentProcessId();

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct ProtoString_1413B9650;
struct InlineString14151A640
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char pBuffer[0x10];
};
struct D2Message14151A640Strc
{
    const void* pVTable;
    InlineString14151A640 Name;
    long long n30;
    ProtoString_1413B9650* p38;
    int n40;
};
void* sub_00000001414151A640(D2Message14151A640Strc* pObject);   // 0x000000014151A640

extern const char g_00000001417320F0[];   // 0x00000001417320F0

struct RefCountBase_1414DFC80
{
    const void* pVtbl;                      // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
    RefCountBase_1414DFC80() : nUses(1), nWeaks(1) {}
};

// A make_shared control block from the default allocator, holding the message in place.
struct RefCountObj_1414DFC80 : RefCountBase_1414DFC80
{
    union
    {
        D2Message14151A640Strc tValue;      // 0x10
    };
    RefCountObj_1414DFC80()
    {
        pVtbl = g_00000001417320F0;
        sub_00000001414151A640(&tValue);
    }
    ~RefCountObj_1414DFC80() {}
};

struct SharedPtr_1414DFC80
{
    D2Message14151A640Strc* pValue;
    RefCountObj_1414DFC80* pRep;
};

// Makes a shared message, marks its first field present and stores the process id (the current one when zero).
// 0x00000001414DFC80
SharedPtr_1414DFC80 sub_00000001414DFC80(unsigned int nProcessId)
{
    void* pMemory = GetAllocator()->Allocate(sizeof(RefCountObj_1414DFC80), 0x10);
    RefCountObj_1414DFC80* pRep = pMemory ? new (pMemory) RefCountObj_1414DFC80() : 0;
    SharedPtr_1414DFC80 tResult;
    tResult.pRep = pRep;
    tResult.pValue = &pRep->tValue;
    if (!nProcessId)
        nProcessId = GetCurrentProcessId();
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(&pRep->tValue) + 0x30) |= 1;
    pRep->tValue.n40 = nProcessId;
    return tResult;
}
