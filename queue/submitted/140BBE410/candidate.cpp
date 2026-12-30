struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
// non-original: the link knew that nothing takes this pointer's address; internal linkage tells the compiler the same.
static IAllocator* g_pAllocator;   // 0x0000000141E3F510
// The default allocator, which is installed on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = (IAllocator*)&g_DefaultAllocator;
    }
    return g_pAllocator;
}
inline void* operator new(unsigned long long, void* p) noexcept { return p; }
inline void* operator new(unsigned long long nSize, int nAlignment) noexcept { return GetAllocator()->Alloc(nSize, nAlignment); }



struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);

struct Source_1410A0F20;
struct Element_14106FEC0;
struct Vector_14106FF30
{
    Element_14106FEC0* pFirst;              // 0x00
    Element_14106FEC0* pLast;               // 0x08
    Element_14106FEC0* pEnd;                // 0x10

    Vector_14106FF30() : pFirst(nullptr), pLast(nullptr), pEnd(nullptr) {}
};
// The base: subscribes to the events of its owner when it is made.
struct Session_1410A0F20
{
    virtual void Slot0();   // 0x00000001410643D0
    Source_1410A0F20* pOwner;               // 0x08
    Vector_14106FF30 tRemovers;             // 0x10

    __forceinline Session_1410A0F20(Source_1410A0F20* owner) : pOwner(owner) { Subscribe(); }
    void Subscribe();   // 0x00000001410A0F20
};
struct Mutex_140BBE410
{
    char aSection[0x28];                    // 0x00

    Mutex_140BBE410() { InitializeCriticalSection((_RTL_CRITICAL_SECTION*)aSection); }
};
struct Map_140BBE410
{
    unsigned long long nBucketCount;        // 0x00
    void* ppBuckets;                        // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    Map_140BBE410() { nBucketCount = 8; nSize = 0; ppBuckets = nullptr; fMaxLoadFactor = 1.0f; }
};
struct Guarded_140BBE410
{
    unsigned int nCount;                    // 0x00
    unsigned long long nBucketCount;        // 0x08
    void* ppBuckets;                        // 0x10
    unsigned long long nSize;               // 0x18
    float fMaxLoadFactor;                   // 0x20

    Guarded_140BBE410() { nCount = 0; nBucketCount = 8; nSize = 0; ppBuckets = nullptr; fMaxLoadFactor = 1.0f; }
};
struct Maps_140BBE410
{
    Map_140BBE410 tFirst;                         // 0x00
    Map_140BBE410 tSecond;                        // 0x20
};
extern "C" void* memset(void*, int, unsigned long long);
struct Payload_140BBE410
{
    unsigned long long nValue;              // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20

    Payload_140BBE410() { p08 = nullptr; p10 = nullptr; p18 = nullptr; p20 = nullptr; nValue = 1; }
};
struct Object_140BBE410 : Session_1410A0F20   // 0x148
{
    virtual void Slot0() override;   // 0x0000000141066DF0
    Maps_140BBE410* pMaps;                        // 0x28
    Mutex_140BBE410 tMutexA;                      // 0x30
    Guarded_140BBE410 tMapA;                      // 0x58
    Mutex_140BBE410 tMutexB;                      // 0x80
    Guarded_140BBE410 tMapB;                      // 0xA8
    struct Section { char a[0x28]; Section() { InitializeCriticalSection((_RTL_CRITICAL_SECTION*)a); } } tSection;   // 0xD0
    Payload_140BBE410 tFirst;                     // 0xF8
    Payload_140BBE410 tSecond;                    // 0x120

    __forceinline Object_140BBE410(Source_1410A0F20* pOwner) : Session_1410A0F20(pOwner), pMaps(new (16) Maps_140BBE410) {}
};
struct Holder_140BBE410
{
    Object_140BBE410* p;

    explicit Holder_140BBE410(Object_140BBE410* pObject) : p(pObject) {}
};

// Makes the object for the owner and hands it over.
// 0x0000000140BBE410
Holder_140BBE410* sub_0000000140BBE410(Holder_140BBE410* pResult, Source_1410A0F20* pOwner)
{
    void* pMemory = GetAllocator()->Alloc(sizeof(Object_140BBE410), 16);
    if (pMemory)
        pResult->p = new (pMemory) Object_140BBE410(pOwner);
    else
        pResult->p = nullptr;
    return pResult;
}
