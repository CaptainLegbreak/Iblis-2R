// iblis: std:c++17
#include <xmmintrin.h>
#include <intrin.h>
// non-original: a store or load written as an intrinsic, which the compiler moves less freely than a plain one
template<unsigned long long N> struct Raw_L;
template<> struct Raw_L<1> { typedef char T; static __forceinline void Put(volatile void* p, char v) { __iso_volatile_store8((volatile char*)p, v); } static __forceinline char Get(const volatile void* p) { return __iso_volatile_load8((const volatile char*)p); } };
template<> struct Raw_L<2> { typedef short T; static __forceinline void Put(volatile void* p, short v) { __iso_volatile_store16((volatile short*)p, v); } static __forceinline short Get(const volatile void* p) { return __iso_volatile_load16((const volatile short*)p); } };
template<> struct Raw_L<4> { typedef int T; static __forceinline void Put(volatile void* p, int v) { __iso_volatile_store32((volatile int*)p, v); } static __forceinline int Get(const volatile void* p) { return __iso_volatile_load32((const volatile int*)p); } };
template<> struct Raw_L<8> { typedef __int64 T; static __forceinline void Put(volatile void* p, __int64 v) { __iso_volatile_store64((volatile __int64*)p, v); } static __forceinline __int64 Get(const volatile void* p) { return __iso_volatile_load64((const volatile __int64*)p); } };
template<class D, class V> __forceinline void Put_L(D& d, V v) { D t = (D)v; Raw_L<sizeof(D)>::Put(&d, *(typename Raw_L<sizeof(D)>::T*)&t); }
template<class V> __forceinline void Put_L(float& d, V v) { _mm_store_ss(&d, _mm_set_ss((float)v)); }
template<class D> __forceinline D Get_L(const D& d) { typename Raw_L<sizeof(D)>::T t = Raw_L<sizeof(D)>::Get(&d); return *(D*)&t; }
__forceinline float Get_L(const float& d) { return _mm_cvtss_f32(_mm_load_ss(&d)); }
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(struct D2CriticalSectionStrc* pSection);

// std::shared_ptr control block.
struct RefCount_1404E8CE0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;  // 0x08
    long volatile nWeaks; // 0x0C
    __forceinline bool AddRefIfUsed()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
    __forceinline void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            long nLeft = _InterlockedExchangeAdd(&nWeaks, -1);
            if (nLeft - 1 == 0)
                DeleteThis();
        }
    }
};
struct D2LockStrc
{
    D2CriticalSectionStrc* pSection; // 0x00
};
struct Target_140090FE0;
// A named file of the store: its lock, shared with the store, and its contents.
struct File_1404E8CE0 : D2LockStrc
{
    RefCount_1404E8CE0* pRefCount; // 0x08
    Target_140090FE0* pContents;   // 0x10
    ~File_1404E8CE0()
    {
        if (pRefCount)
            pRefCount->Release();
    }
};
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock);
struct SaveFile_1404E8CE0
{
    void* pLock;       // 0x00
    void* p08;         // 0x08
    void* p10;         // 0x10
    char aUnk18[0x40]; // 0x18
    int nState;        // 0x58
    __forceinline void Cancel()
    {
        AcquireSRWLockExclusive(this);
        nState = 5;
        p10 = nullptr;
        ReleaseSRWLockExclusive(this);
    }
};
void sub_0000000140090F10(D2LockStrc* pUnused, D2LockStrc& tLock); // 0x0000000140090F10
// iblis: differs nothing passes the unused first argument; this view hands over the lock itself, as 0x140090FE0 does
SaveFile_1404E8CE0* sub_00000001407C9B70(Target_140090FE0* pContents, const char* szName, bool bQuiet); // 0x00000001407C9B70
extern "C" unsigned long long __cdecl strlen(const char* pText);
#pragma intrinsic(strlen)
struct String_14005CEC0;
void sub_000000014005CEC0(String_14005CEC0* pString, unsigned long long nRequired); // 0x000000014005CEC0
void sub_000000014005F130(void* pOwner, void* pData, __int64 nCount);               // 0x000000014005F130
struct String_140BC5440
{
    char* pData;                  // 0x00
    unsigned long long nSize;     // 0x08
    unsigned long long nCapacity; // 0x10
    char aBuffer[0x10];           // 0x18
    String_140BC5440(const char* pText, unsigned long long nLength);
    __forceinline ~String_140BC5440()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};
String_140BC5440 sub_0000000140BC5440(unsigned long long nValue); // 0x0000000140BC5440
static __forceinline unsigned long long Length(const char* sz)
{
    return *sz ? strlen(sz) : 0;
}
// A string with a 32-byte buffer of its own; the top bit of the capacity marks that buffer.
struct Name_1404E8CE0
{
    char* pData;                  // 0x00
    unsigned long long nSize;     // 0x08
    unsigned long long nCapacity; // 0x10
    char aBuffer[0x20];           // 0x18
    __forceinline Name_1404E8CE0(const char* sz)
    {
        nSize = 0;
        pData = aBuffer;
        aBuffer[0] = 0;
        const unsigned long long nLength = Length(sz);
        nCapacity = 0x800000000000001F;
        Assign(sz, nLength);
    }
    __forceinline void Assign(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CEC0(reinterpret_cast<String_14005CEC0*>(this), nLength);
        if (nLength)
            memcpy(pData, pText, nLength);
        pData[nLength] = 0;
        nSize = nLength;
    }
    __forceinline void Append(const char* pText, unsigned long long nLength)
    {
        sub_000000014005F130(this, const_cast<char*>(pText), nLength);
    }
    __forceinline void Append(const String_140BC5440& tText)
    {
        Append(tText.pData, tText.nSize);
    }
    __forceinline ~Name_1404E8CE0()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};
struct Remover_1404E8CE0
{
    File_1404E8CE0* pFile; // 0x00
    bool sub_00000001404E8CE0(const char* szSuffix, const char* szPrefix, const unsigned long long* pId);
};

// Builds a save file's name from a prefix, an optional number and a suffix, and cancels that file in the locked
// folder; false when there is none.
// 0x00000001404E8CE0
bool Remover_1404E8CE0::sub_00000001404E8CE0(const char* szSuffix, const char* szPrefix, const unsigned long long* pId)
{
    bool bFound = false;
    Name_1404E8CE0 tName(szPrefix);
    if (pId)
    {
        tName.Append(sub_0000000140BC5440(*pId));
    }
    tName.Append(szSuffix, Length(szSuffix));
    File_1404E8CE0& tFile = *pFile;
    sub_0000000140090F10(&tFile, tFile);
    SaveFile_1404E8CE0* pSave = sub_00000001407C9B70(tFile.pContents, Get_L(tName.pData), true);
    if (pSave)
    {
        pSave->Cancel();
        bFound = true;
    }
    LeaveCriticalSection(tFile.pSection);
    return bFound;
}
