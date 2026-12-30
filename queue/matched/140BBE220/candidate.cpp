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
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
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
extern "C" void* memset(void*, int, unsigned long long);
struct Session_1410A0F20
{
    virtual void Slot0();   // 0x00000001410643D0
    Source_1410A0F20* pOwner;               // 0x08
    Vector_14106FF30 tRemovers;             // 0x10

    __forceinline Session_1410A0F20(Source_1410A0F20* owner) : pOwner(owner) { Subscribe(); }
    void Subscribe();   // 0x00000001410A0F20
};
struct Mutex_140BBE220
{
    char aSection[0x28];                    // 0x00

    Mutex_140BBE220() { InitializeCriticalSection((_RTL_CRITICAL_SECTION*)aSection); }
};
struct Guarded_140BBE220
{
    unsigned int nCount;                    // 0x00
    unsigned long long nBucketCount;        // 0x08
    void* ppBuckets;                        // 0x10
    unsigned long long nSize;               // 0x18
    float fMaxLoadFactor;                   // 0x20

    Guarded_140BBE220() { nCount = 0; nBucketCount = 8; nSize = 0; ppBuckets = nullptr; fMaxLoadFactor = 1.0f; }
};
struct String_140BBE220
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    String_140BBE220() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
};
struct Entry_140BBE220
{
    char a[0x20];
};
struct EntryArray_140BBE220
{
    Entry_140BBE220* pData;                       // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    Entry_140BBE220 aBuffer[20];                  // 0x18

    EntryArray_140BBE220() { nSize = 0; pData = aBuffer; nCapacity = 0x8000000000000014; }
};
// What every message starts with; the presence bits are cleared last.
struct MessageHead_140BBE220
{
    void* pUnknown;                         // 0x00
    unsigned int nPresent;                  // 0x08
    unsigned int nCachedSize;               // 0x0C
    unsigned int nValue;                    // 0x10

    MessageHead_140BBE220() : pUnknown(nullptr), nCachedSize(0), nValue(0) { memset(&nPresent, 0, sizeof(nPresent)); }
};
struct Settings_140BBE220
{
    virtual void Slot0();   // 0x00000001410F0F90
    MessageHead_140BBE220 tHead;            // 0x08
    String_140BBE220 tName;                 // 0x20
};
struct Object_140BBE220 : Session_1410A0F20   // 0x458
{
    virtual void Slot0() override;   // 0x000000014109E920
    Settings_140BBE220 tSettings;                 // 0x28
    bool b70;                               // 0x70
    Vector_14106FF30 tValues;               // 0x78
    EntryArray_140BBE220 tEntries;                // 0x90
    Mutex_140BBE220 tMutexA;                      // 0x328
    Guarded_140BBE220 tMapA;                      // 0x350
    Mutex_140BBE220 tMutexB;                      // 0x378
    Guarded_140BBE220 tMapB;                      // 0x3A0
    Mutex_140BBE220 tMutexC;                      // 0x3C8
    Guarded_140BBE220 tMapC;                      // 0x3F0
    Mutex_140BBE220 tMutexD;                      // 0x418
    Vector_14106FF30 tLast;                 // 0x440

    __forceinline Object_140BBE220(Source_1410A0F20* pOwner) : Session_1410A0F20(pOwner), b70(false) {}
};
struct Holder_140BBE220
{
    Object_140BBE220* p;

    explicit Holder_140BBE220(Object_140BBE220* pObject) : p(pObject) {}
};

// Makes the object for the owner and hands it over.
// 0x0000000140BBE220
Holder_140BBE220 sub_0000000140BBE220(Source_1410A0F20* pOwner)
{
    void* pMemory = GetAllocator()->Alloc(sizeof(Object_140BBE220), 16);
    if (pMemory)
        return Holder_140BBE220(new (pMemory) Object_140BBE220(pOwner));
    return Holder_140BBE220(nullptr);
}
