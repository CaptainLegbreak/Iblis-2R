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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct ProtoString_14132B2C0;
struct InlineString14148C000
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char pBuffer[0x10];
};
struct D2Message14151A640Strc
{
    const void* pVTable;
    InlineString14148C000 Name;
    long long n30;
    ProtoString_14132B2C0* p38;
    int n40;
};
void* sub_00000001414151A640(D2Message14151A640Strc* pObject);   // 0x000000014148C000

extern const char g_0000000141645AF8[];   // 0x0000000141645AF8

struct RefCountBase_141451650
{
    const void* pVtbl;                      // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
    RefCountBase_141451650() : nUses(1), nWeaks(1) {}
};

// A make_shared control block from the default allocator, holding the message in place.
struct RefCountObj_141451650 : RefCountBase_141451650
{
    union
    {
        D2Message14151A640Strc tValue;      // 0x10
    };
    RefCountObj_141451650()
    {
        pVtbl = g_0000000141645AF8;
        sub_00000001414151A640(&tValue);
    }
    ~RefCountObj_141451650() {}
};

struct SharedPtr_141451650
{
    D2Message14151A640Strc* pValue;
    RefCountObj_141451650* pRep;
};

// Makes a shared message, marks its first field present and stores the process id (the current one when zero).
// 0x0000000141451650
SharedPtr_141451650 sub_0000000141451650(unsigned int nProcessId)
{
    void* pMemory = GetAllocator()->Allocate(sizeof(RefCountObj_141451650), 0x10);
    RefCountObj_141451650* pRep = pMemory ? new (pMemory) RefCountObj_141451650() : 0;
    SharedPtr_141451650 tResult;
    tResult.pRep = pRep;
    tResult.pValue = &pRep->tValue;
    if (!nProcessId)
        nProcessId = GetCurrentProcessId();
    *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(&pRep->tValue) + 0x30) |= 1;
    pRep->tValue.n40 = nProcessId;
    return tResult;
}
