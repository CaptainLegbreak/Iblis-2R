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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780
// The default allocator, which is installed on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = (IAllocator*)&g_DefaultAllocator;
    }
    return g_pAllocator;
}
inline void* operator new(unsigned long long, void* p) noexcept { return p; }
inline void* operator new(unsigned long long nSize, int nAlignment) noexcept { return GetAllocator()->Alloc(nSize, nAlignment); }



struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);

struct Source_141125650;
struct Element_1410F41A0;
struct Vector_1410F4210
{
    Element_1410F41A0* pFirst;              // 0x00
    Element_1410F41A0* pLast;               // 0x08
    Element_1410F41A0* pEnd;                // 0x10

    Vector_1410F4210() : pFirst(nullptr), pLast(nullptr), pEnd(nullptr) {}
};
// The base: subscribes to the events of its owner when it is made.
struct Session_141125650
{
    virtual void Slot0();   // 0x00000001410E86A0
    Source_141125650* pOwner;               // 0x08
    Vector_1410F4210 tRemovers;             // 0x10

    __forceinline Session_141125650(Source_141125650* owner) : pOwner(owner) { Subscribe(); }
    void Subscribe();   // 0x0000000141125650
};
struct Mutex_140C39440
{
    char aSection[0x28];                    // 0x00

    Mutex_140C39440() { InitializeCriticalSection((_RTL_CRITICAL_SECTION*)aSection); }
};
struct Map_140C39440
{
    unsigned long long nBucketCount;        // 0x00
    void* ppBuckets;                        // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    Map_140C39440() { nBucketCount = 8; nSize = 0; ppBuckets = nullptr; fMaxLoadFactor = 1.0f; }
};
struct Guarded_140C39440
{
    unsigned int nCount;                    // 0x00
    unsigned long long nBucketCount;        // 0x08
    void* ppBuckets;                        // 0x10
    unsigned long long nSize;               // 0x18
    float fMaxLoadFactor;                   // 0x20

    Guarded_140C39440() { nCount = 0; nBucketCount = 8; nSize = 0; ppBuckets = nullptr; fMaxLoadFactor = 1.0f; }
};
struct Maps_140C39440
{
    Map_140C39440 tFirst;                         // 0x00
    Map_140C39440 tSecond;                        // 0x20
};
extern "C" void* memset(void*, int, unsigned long long);
struct Payload_140C39440
{
    unsigned long long nValue;              // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20

    Payload_140C39440() { p08 = nullptr; p10 = nullptr; p18 = nullptr; p20 = nullptr; nValue = 1; }
};
struct Object_140C39440 : Session_141125650   // 0x148
{
    virtual void Slot0() override;   // 0x00000001410EB0C0
    Maps_140C39440* pMaps;                        // 0x28
    Mutex_140C39440 tMutexA;                      // 0x30
    Guarded_140C39440 tMapA;                      // 0x58
    Mutex_140C39440 tMutexB;                      // 0x80
    Guarded_140C39440 tMapB;                      // 0xA8
    struct Section { char a[0x28]; Section() { InitializeCriticalSection((_RTL_CRITICAL_SECTION*)a); } } tSection;   // 0xD0
    Payload_140C39440 tFirst;                     // 0xF8
    Payload_140C39440 tSecond;                    // 0x120

    __forceinline Object_140C39440(Source_141125650* pOwner) : Session_141125650(pOwner), pMaps(new (16) Maps_140C39440) {}
};
struct Holder_140C39440
{
    Object_140C39440* p;

    explicit Holder_140C39440(Object_140C39440* pObject) : p(pObject) {}
};

// Makes the object for the owner and hands it over.
// 0x0000000140C39440
Holder_140C39440* sub_0000000140C39440(Holder_140C39440* pResult, Source_141125650* pOwner)
{
    void* pMemory = GetAllocator()->Alloc(sizeof(Object_140C39440), 16);
    if (pMemory)
        pResult->p = new (pMemory) Object_140C39440(pOwner);
    else
        pResult->p = nullptr;
    return pResult;
}
