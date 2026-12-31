// iblis: std:c++17
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
extern "C" unsigned long long __cdecl strlen(const char* pText);
#pragma intrinsic(memcpy, strlen)
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void AcquireSRWLockShared(_RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockShared(_RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* SRWLock);
extern char g_0000000141D5CC08[];   // 0x0000000141D5CC08

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0
{
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
inline unsigned long long TextLength(const char* pText) { return *pText ? strlen(pText) : 0; }

// A path with a 0x9A-character buffer of its own; the capacity's top bit marks that buffer.
struct String_140064800
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x9B];                     // 0x18

    String_140064800(const char* pText);   // 0x0000000140064800
    __forceinline String_140064800(const char* pText, int);
    __forceinline ~String_140064800()
    {
        if (!(nCapacity & 0x8000000000000000ULL))
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
// The verified constructor once more, for the place where it is inlined.
__forceinline String_140064800::String_140064800(const char* pText, int)
{
    nSize = 0;
    pData = aBuffer;
    nCapacity = 0x800000000000000FULL;
    *pData = 0;
    unsigned long long nLength;
    if (*pText)
    {
        nLength = strlen(pText);
        nCapacity = 0x800000000000009AULL;
        ((String_1400357E0*)this)->reserve(nLength);
        if (nLength)
            memcpy(pData, pText, nLength);
    }
    else
    {
        nLength = 0;
        nCapacity = 0x800000000000009AULL;
        ((String_1400357E0*)this)->reserve(0);
    }
    pData[nLength] = 0;
    nSize = nLength;
}
struct Payload_14025E210;
void** sub_00000001407E07F0(void* pMap, Payload_14025E210& tKey);   // 0x00000001407E07F0
// The place of a path in the global table. The callee never reads its first argument and no call sets it, so what stood here isn't known.
inline void*& Place(const String_140064800& tKey) { return *sub_00000001407E07F0(nullptr, (Payload_14025E210&)tKey); }

struct Object_1407E1800
{
    long nReferences;                       // 0x00
    char a04[0x34];
    String_1400357E0 sPath;                 // 0x38
};
Object_1407E1800* sub_00000001407E1800();   // 0x00000001407E1800
void sub_00000001407DBB70(void* pObject);   // 0x00000001407DBB70

// A counted reference to a texture.
struct TextureRef_1407D48E0
{
    Object_1407E1800* p;                    // 0x00

    TextureRef_1407D48E0() : p(nullptr) {}
    TextureRef_1407D48E0(TextureRef_1407D48E0&& o) : p(o.p) { o.p = nullptr; }
    TextureRef_1407D48E0(const TextureRef_1407D48E0& o) : p(o.p)
    {
        if (o.p)
            _InterlockedExchangeAdd(&o.p->nReferences, 1);
    }
    ~TextureRef_1407D48E0()
    {
        if (p)
            sub_00000001407DBB70(p);
    }
    TextureRef_1407D48E0& operator=(TextureRef_1407D48E0&& o)
    {
        if (p)
            sub_00000001407DBB70(p);
        p = o.p;
        o.p = nullptr;
        return *this;
    }
    void Set(Object_1407E1800* pNew)
    {
        if (pNew != p)
        {
            if (p)
                sub_00000001407DBB70(p);
            p = pNew;
            if (pNew)
                _InterlockedExchangeAdd(&pNew->nReferences, 1);
        }
    }
    TextureRef_1407D48E0& operator=(Object_1407E1800* pNew)
    {
        if (pNew)
            _InterlockedExchangeAdd(&pNew->nReferences, 1);
        if (p)
            sub_00000001407DBB70(p);
        p = pNew;
        return *this;
    }
};
extern TextureRef_1407D48E0 g_0000000141D5CC40;   // 0x0000000141D5CC40

struct SharedLock
{
    _RTL_SRWLOCK* pLock;                    // 0x00
    bool bLocked;                           // 0x08

    explicit SharedLock(_RTL_SRWLOCK* p) : pLock(p), bLocked(true) { AcquireSRWLockShared(p); }
    ~SharedLock()
    {
        if (bLocked)
            ReleaseSRWLockShared(pLock);
    }
};
struct ExclusiveLock
{
    _RTL_SRWLOCK* pLock;                    // 0x00
    bool bLocked;                           // 0x08

    explicit ExclusiveLock(_RTL_SRWLOCK* p) : pLock(p), bLocked(true) { AcquireSRWLockExclusive(p); }
    ~ExclusiveLock()
    {
        if (bLocked)
            ReleaseSRWLockExclusive(pLock);
    }
};
struct PlainLock_1407E18A0
{
    _RTL_SRWLOCK* pLock;                    // 0x00

    explicit PlainLock_1407E18A0(_RTL_SRWLOCK* p) : pLock(p) { AcquireSRWLockExclusive(p); }
    ~PlainLock_1407E18A0() { ReleaseSRWLockExclusive(pLock); }
};
struct Lookup_1407E25B0
{
    const char* szPath;                     // 0x00

    TextureRef_1407D48E0 Get(SharedLock& tLock) const;   // 0x00000001407E25B0
};
struct Lookup_1407E28A0
{
    const char* szPath;                     // 0x00

    TextureRef_1407D48E0 Get(ExclusiveLock& tLock) const;   // 0x00000001407E28A0
};

namespace {
// Gives the texture that belongs to a path. One that isn't in the table yet gets an empty entry, so that others wait for it, and is loaded;
// when that fails, the table and the caller get the texture that stands for a missing one.
// The verified body, kept in this unit so that the compiler knows, as link-time code generation did, that the result's address goes nowhere.
// 0x00000001407E18A0
__declspec(noinline) TextureRef_1407D48E0 sub_00000001407E18A0(const char* szPath, void (*pfnLoad)())
{
    typedef bool Load(const String_140064800& sPath, TextureRef_1407D48E0& tTexture);
    _RTL_SRWLOCK* const pTableLock = (_RTL_SRWLOCK*)g_0000000141D5CC08;
    const Lookup_1407E25B0 tLookup = { szPath };
    TextureRef_1407D48E0 tTexture;
    {
        SharedLock tLock(pTableLock);
        tTexture = tLookup.Get(tLock);
        if (tTexture.p)
            return tTexture;
    }
    {
        ExclusiveLock tLock(pTableLock);
        tTexture = ((const Lookup_1407E28A0&)tLookup).Get(tLock);
        if (tTexture.p)
            return tTexture;
        tTexture = sub_00000001407E1800();
        tTexture.p->sPath.assign(szPath, TextLength(szPath));
        Place(String_140064800(szPath, 0)) = nullptr;
    }
    const bool bLoaded = ((Load*)pfnLoad)(szPath, tTexture);
    if (!bLoaded)
    {
        const PlainLock_1407E18A0 tLock(pTableLock);
        Place(szPath) = g_0000000141D5CC40.p;
        return g_0000000141D5CC40;
    }
    return tTexture;
}
}

void sub_00000001407DD150();   // 0x00000001407DD150
struct View_1408551E0;
String_1400357E0* sub_00000001408551E0(String_1400357E0* pString, const View_1408551E0* pView);   // 0x00000001408551E0
// A path with room for 779 characters of its own.
struct Path_140866B60
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: the buffer is part of the object
    char aBuffer[0x310];                    // 0x18

    Path_140866B60(const Path_140866B60& o) { sub_00000001408551E0((String_1400357E0*)this, (const View_1408551E0*)&o); }
    ~Path_140866B60()
    {
        if (nCapacity >= 0)
            {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

// One material and the textures that belong to it.
struct Entry_140866B60
{
    void* pKey;                             // 0x00
    char a08[0x60];

    TextureRef_1407D48E0& At(int n) { return *(TextureRef_1407D48E0*)((char*)this + n); }
};
struct Entries_140866B60
{
    Entry_140866B60* pData;                 // 0x00
    unsigned long long nCount;              // 0x08
};
struct Queue_14006E900;
extern Queue_14006E900* g_0000000141CFB8A0;   // 0x0000000141CFB8A0

// A texture that is to be loaded into one place of an entry.
struct Load_140866B60
{
    void* pKey;                             // 0x00
    Path_140866B60 sPath;                   // 0x08
    int nOffset;                            // 0x330
    _RTL_SRWLOCK* pLock;                    // 0x338

    void Run() const
    {
        const TextureRef_1407D48E0 tTexture = sub_00000001407E18A0(sPath.pData, sub_00000001407DD150);
        const PlainLock_1407E18A0 tLock(pLock);
        Entries_140866B60* const pEntries = (Entries_140866B60*)g_0000000141CFB8A0;
        Entry_140866B60* const pEnd = pEntries->pData + pEntries->nCount;
        for (Entry_140866B60* pEntry = pEntries->pData; pEntry != pEnd; ++pEntry)
        {
            if (pEntry->pKey == pKey)
            {
                pEntry->At(nOffset).Set(tTexture.p);
                break;
            }
        }
    }
};
// The load in the form that the thread pool runs.
struct Job_140866B60
{
    virtual bool Do();                      // 0x0000000140866B60

    Load_140866B60 tLoad;                   // 0x08
};

// Loads a texture and puts it into its entry, if that one is still there.
// 0x0000000140866B60
bool Job_140866B60::Do()
{
    Load_140866B60 tCopy(tLoad);
    tCopy.Run();
    return true;
}
