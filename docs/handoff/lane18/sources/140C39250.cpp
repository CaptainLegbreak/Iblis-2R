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
extern "C" void* memset(void*, int, unsigned long long);
struct Session_141125650
{
    virtual void Slot0();   // 0x00000001410E86A0
    Source_141125650* pOwner;               // 0x08
    Vector_1410F4210 tRemovers;             // 0x10

    __forceinline Session_141125650(Source_141125650* owner) : pOwner(owner) { Subscribe(); }
    void Subscribe();   // 0x0000000141125650
};
struct Mutex_140C39250
{
    char aSection[0x28];                    // 0x00

    Mutex_140C39250() { InitializeCriticalSection((_RTL_CRITICAL_SECTION*)aSection); }
};
struct Guarded_140C39250
{
    unsigned int nCount;                    // 0x00
    unsigned long long nBucketCount;        // 0x08
    void* ppBuckets;                        // 0x10
    unsigned long long nSize;               // 0x18
    float fMaxLoadFactor;                   // 0x20

    Guarded_140C39250() { nCount = 0; nBucketCount = 8; nSize = 0; ppBuckets = nullptr; fMaxLoadFactor = 1.0f; }
};
struct String_140C39250
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    String_140C39250() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
};
struct Entry_140C39250
{
    char a[0x20];
};
struct EntryArray_140C39250
{
    Entry_140C39250* pData;                       // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    Entry_140C39250 aBuffer[20];                  // 0x18

    EntryArray_140C39250() { nSize = 0; pData = aBuffer; nCapacity = 0x8000000000000014; }
};
struct Settings_140C39250
{
    virtual void Slot0();   // 0x0000000141175440
    void* p08;                              // 0x08
    unsigned int n10;
    unsigned int a14[2];
    String_140C39250 tName;                       // 0x20

    __forceinline Settings_140C39250() : p08(nullptr), a14() { memset(&n10, 0, sizeof(n10)); }
};
struct Object_140C39250 : Session_141125650   // 0x458
{
    virtual void Slot0() override;   // 0x0000000141123050
    Settings_140C39250 tSettings;                 // 0x28
    bool b70;                               // 0x70
    Vector_1410F4210 tValues;               // 0x78
    EntryArray_140C39250 tEntries;                // 0x90
    Mutex_140C39250 tMutexA;                      // 0x328
    Guarded_140C39250 tMapA;                      // 0x350
    Mutex_140C39250 tMutexB;                      // 0x378
    Guarded_140C39250 tMapB;                      // 0x3A0
    Mutex_140C39250 tMutexC;                      // 0x3C8
    Guarded_140C39250 tMapC;                      // 0x3F0
    Mutex_140C39250 tMutexD;                      // 0x418
    Vector_1410F4210 tLast;                 // 0x440

    __forceinline Object_140C39250(Source_141125650* pOwner) : Session_141125650(pOwner), b70(false) {}
};
struct Holder_140C39250
{
    Object_140C39250* p;

    explicit Holder_140C39250(Object_140C39250* pObject) : p(pObject) {}
};

// Makes the object for the owner and hands it over.
// 0x0000000140C39250
Holder_140C39250* sub_0000000140C39250(Holder_140C39250* pResult, Source_141125650* pOwner)
{
    void* pMemory = GetAllocator()->Alloc(sizeof(Object_140C39250), 16);
    if (pMemory)
    {
        pResult->p = new (pMemory) Object_140C39250(pOwner);
        return pResult;
    }
    pResult->p = nullptr;
    return pResult;
}
