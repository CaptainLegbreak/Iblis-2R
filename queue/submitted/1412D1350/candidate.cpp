#include <new>
#include <string.h>
#include <intrin.h>
#pragma intrinsic(_InterlockedExchangeAdd, __stosb)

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

void* sub_0000000140752F30(unsigned long long nBytes);   // 0x0000000140752F30
void sub_0000000140752EC0(void* pMemory, unsigned long long nBytes);   // 0x0000000140752EC0

[[noreturn]] void sub_0000000140177220();   // 0x0000000140177220
// iblis: differs its body only throws, so it never returns; the original ends the call with int3

// The program's own allocation for its standard containers.
template<class T> struct Allocator_1412D2950
{
    T* allocate(unsigned long long n) { return static_cast<T*>(sub_0000000140752F30(n * sizeof(T))); }
    void deallocate(T* p, unsigned long long n) { sub_0000000140752EC0(p, n * sizeof(T)); }
};
namespace
{
// The engine's byte vector (first, last, end).
struct ByteVector_1412D2830
{
    unsigned char* pFirst;                  // 0x00
    unsigned char* pLast;                   // 0x08
    unsigned char* pEnd;                    // 0x10

    static unsigned long long MaxSize() { return 0x7FFFFFFFFFFFFFFFull; }

    unsigned long long CalculateGrowth(unsigned long long nNewSize) const
    {
        const unsigned long long nOldCapacity = pEnd - pFirst;
        const unsigned long long nMax = MaxSize();
        if (nOldCapacity > nMax - nOldCapacity / 2)
            return nMax;
        const unsigned long long nGeometric = nOldCapacity + nOldCapacity / 2;
        if (nGeometric < nNewSize)
            return nNewSize;
        return nGeometric;
    }

    void ResizeReallocate(unsigned long long nNewSize)
    {
        if (nNewSize > MaxSize())
            sub_0000000140177220();
        const unsigned long long nOldSize = pLast - pFirst;
        const unsigned long long nNewCapacity = CalculateGrowth(nNewSize);
        unsigned char* pNew = static_cast<unsigned char*>(sub_0000000140752F30(nNewCapacity));
        memset(pNew + nOldSize, 0, nNewSize - nOldSize);
        memcpy(pNew, pFirst, pLast - pFirst);
        if (pFirst)
            sub_0000000140752EC0(pFirst, pEnd - pFirst);
        pFirst = pNew;
        pLast = pNew + nNewSize;
        pEnd = pNew + nNewCapacity;
    }

    ByteVector_1412D2830() : pFirst(nullptr), pLast(nullptr), pEnd(nullptr) {}
    ~ByteVector_1412D2830()
    {
        if (pFirst)
            sub_0000000140752EC0(pFirst, pEnd - pFirst);
    }
    unsigned char* data() { return pFirst; }
    unsigned long long size() const { return pLast - pFirst; }
    __declspec(noinline) void sub_00000001412D2830(unsigned long long nNewSize);
};

// Resizes the vector, zero-filling what it adds.
// 0x00000001412D2830
void ByteVector_1412D2830::sub_00000001412D2830(unsigned long long nNewSize)
{
    unsigned char* pOldLast = pLast;
    const unsigned long long nOldSize = pOldLast - pFirst;
    if (nNewSize < nOldSize)
    {
        pLast = pFirst + nNewSize;
        return;
    }
    if (nNewSize > nOldSize)
    {
        const unsigned long long nOldCapacity = pEnd - pFirst;
        if (nNewSize > nOldCapacity)
        {
            ResizeReallocate(nNewSize);
            return;
        }
        const unsigned long long nAdded = nNewSize - nOldSize;
        memset(pOldLast, 0, nAdded);
        pLast = pOldLast + nAdded;
    }
}
}
// std::vector<unsigned char>, written out.
struct VectorData_1412D2950
{
    unsigned char* pFirst;                // 0x00
    unsigned char* pLast;                 // 0x08
    unsigned char* pEnd;                  // 0x10
};
struct VectorPair_1412D2950 : Allocator_1412D2950<unsigned char>
{
    VectorData_1412D2950 tValue;                     // 0x00
};
struct ByteVector_1412D2950
{
    VectorPair_1412D2950 tPair;

    Allocator_1412D2950<unsigned char>& GetAllocator() { return tPair; }
    typedef unsigned char* pointer;
    typedef unsigned long long size_type;
    size_type Capacity() const { auto& t = tPair.tValue; return static_cast<size_type>(t.pEnd - t.pFirst); }
    __forceinline size_type CalculateGrowth(const size_type nNewSize) const
    {
        const size_type nOldCapacity = Capacity();
        const size_type nMax = 0x7FFFFFFFFFFFFFFFull;
        if (nOldCapacity > nMax - nOldCapacity / 2)
            return nMax;
        const size_type nGeometric = nOldCapacity + nOldCapacity / 2;
        if (nGeometric < nNewSize)
            return nNewSize;
        return nGeometric;
    }
    __forceinline void ChangeArray(const pointer pNew, const size_type nNewSize, const size_type nNewCapacity)
    {
        auto& tData = tPair.tValue;
        pointer& pFirst = tData.pFirst;
        pointer& pLast = tData.pLast;
        pointer& pEnd = tData.pEnd;
        if (pFirst)
        {
            GetAllocator().deallocate(pFirst, static_cast<size_type>(pEnd - pFirst));
        }
        pFirst = pNew;
        pLast = pNew + nNewSize;
        pEnd = pNew + nNewCapacity;
    }
    static __forceinline pointer Move(const pointer pFrom, const pointer pTo, const pointer pDest)
    {
        memcpy(pDest, pFrom, pTo - pFrom);
        return pDest + (pTo - pFrom);
    }
    __forceinline pointer EmplaceReallocate(const pointer pWhere, const unsigned char& nByte)
    {
        auto& tAllocator = GetAllocator();
        auto& tData = tPair.tValue;
        pointer& pFirst = tData.pFirst;
        pointer& pLast = tData.pLast;
        const auto nWhere = static_cast<size_type>(pWhere - pFirst);
        const auto nOldSize = static_cast<size_type>(pLast - pFirst);
        if (nOldSize == 0x7FFFFFFFFFFFFFFFull)
            sub_0000000140177220();
        const size_type nNewSize = nOldSize + 1;
        const size_type nNewCapacity = CalculateGrowth(nNewSize);
        const pointer pNew = tAllocator.allocate(nNewCapacity);
        *(pNew + nWhere) = nByte;
        if (pWhere == pLast)
        {
            Move(pFirst, pLast, pNew);
        }
        else
        {
            Move(pFirst, pWhere, pNew);
            Move(pWhere, pLast, pNew + nWhere + 1);
        }
        ChangeArray(pNew, nNewSize, nNewCapacity);
        return pNew + nWhere;
    }
};

// push_back of std::vector<unsigned char>: puts a byte behind the last one, in a larger block when there is no room.
// 0x00000001412D2950
static __declspec(noinline) void sub_00000001412D2950(ByteVector_1412D2950* pThis, const unsigned char& nValue)
{
    auto& tData = pThis->tPair.tValue;
    unsigned char* const pLast = tData.pLast;
    if (pLast != tData.pEnd)
    {
        *pLast = nValue;
        ++tData.pLast;
        return;
    }
    pThis->EmplaceReallocate(tData.pLast, nValue);
}
inline unsigned char* CopyRange(const unsigned char* pFrom, const unsigned char* pTo, unsigned char* pDest)
{
    const char* const a = reinterpret_cast<const char*>(pFrom);
    char* const d = reinterpret_cast<char*>(pDest);
    const unsigned long long n = static_cast<unsigned long long>(reinterpret_cast<const char*>(pTo) - a);
    memcpy(d, a, n);
    return reinterpret_cast<unsigned char*>(d + n);
}
// Botan's secure_vector<unsigned char>: its memory is cleared before it is given back.
extern "C" void __cdecl free(void* pMemory);   // 0x00000001414E8158
// iblis: differs the C library function, which takes the block
struct SecureVector_1413B3300
{
    unsigned char* pFirst;                  // 0x00
    unsigned char* pLast;                   // 0x08
    unsigned char* pEnd;                    // 0x10

    void Buy(unsigned long long nCount);   // 0x00000001413B3300
    SecureVector_1413B3300(const unsigned char* pFrom, const unsigned char* pTo) : pFirst(nullptr), pLast(nullptr), pEnd(nullptr)
    {
        const unsigned long long nCount = pTo - pFrom;
        Assign(pFrom, nCount);
    }
    void Assign(const unsigned char* pFrom, unsigned long long nCount)
    {
        if (nCount)
        {
            Buy(nCount);
            pLast = CopyRange(pFrom, pFrom + nCount, pFirst);
        }
    }
    ~SecureVector_1413B3300()
    {
        if (pFirst)
        {
            unsigned char* const p = pFirst;
            __stosb(p, 0, pEnd - pFirst);
            free(p);
            pFirst = nullptr;
            pLast = nullptr;
            pEnd = nullptr;
        }
    }
};
// Botan's DataSource and DataSource_Memory.
extern void* g_0000000141726A08[];   // 0x0000000141726A08
struct MemorySource_1412D1350
{
    void* pVtbl;                            // 0x00
    SecureVector_1413B3300 tSource;         // 0x08
    unsigned long long nOffset;             // 0x20

    MemorySource_1412D1350(const unsigned char* pIn, unsigned long long nLength) : pVtbl(g_0000000141726A08), tSource(pIn, pIn + nLength), nOffset(0) {}
};
struct PublicKey_1412D1350;
PublicKey_1412D1350* sub_00000001413B2AE0(MemorySource_1412D1350& tSource);   // 0x00000001413B2AE0

struct __declspec(novtable) RefCount_1412D1350
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
    virtual void* GetDeleter() = 0;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C

    RefCount_1412D1350() : nUses(1), nWeaks(1) {}
    void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            const long nLeft = _InterlockedExchangeAdd(&nWeaks, -1);
            if (nLeft - 1 == 0)
                DeleteThis();
        }
    }
};
extern void* g_0000000141645D78[];   // 0x0000000141645D78
struct RefCountPointer_1412D1350
{
    void* pVtbl;                            // 0x00
    long nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
    PublicKey_1412D1350* pObject;           // 0x10

    RefCountPointer_1412D1350(PublicKey_1412D1350* p) : pVtbl(g_0000000141645D78), nUses(1), nWeaks(1), pObject(p) {}
};
// A shared pointer to the key.
struct Object_1412D1350
{
    PublicKey_1412D1350* pObject;           // 0x00
    RefCount_1412D1350* pRefCount;          // 0x08

    Object_1412D1350() : pObject(nullptr), pRefCount(nullptr) {}
    explicit Object_1412D1350(PublicKey_1412D1350* p) : pObject(p)
    {
        void* const pMemory = GetAllocator()->Allocate(sizeof(RefCountPointer_1412D1350), 0x10);
        pRefCount = reinterpret_cast<RefCount_1412D1350*>(pMemory ? new (pMemory) RefCountPointer_1412D1350(p) : nullptr);
    }
    ~Object_1412D1350()
    {
        if (pRefCount)
            pRefCount->Release();
    }
    void Reset(PublicKey_1412D1350* p)
    {
        Object_1412D1350 t(p);
        pObject = t.pObject;
        // non-original: an empty loop, which keeps the store above ahead of the read below
        for (int nOnce = 1; nOnce; --nOnce) {}
        RefCount_1412D1350*& rCount = pRefCount;
        RefCount_1412D1350* const pOld = rCount;
        rCount = t.pRefCount;
        t.pRefCount = pOld;
    }
};
inline PublicKey_1412D1350* LoadKey(ByteVector_1412D2830& tText)
{
    MemorySource_1412D1350 tSource(tText.data(), tText.size());
    return sub_00000001413B2AE0(tSource);
}
extern const char g_000000014170D670[];   // 0x000000014170D670

struct KeyHolder_1412D1350
{
    Object_1412D1350 tKey;                  // 0x00

    KeyHolder_1412D1350();
};

// Loads the public key that is built into the program.
// 0x00000001412D1350
KeyHolder_1412D1350::KeyHolder_1412D1350()
{
    ByteVector_1412D2830 tText;
    tText.sub_00000001412D2830(461);
    memcpy(tText.data(), g_000000014170D670, tText.size());
    sub_00000001412D2950(reinterpret_cast<ByteVector_1412D2950*>(&tText), 0);
    tKey.Reset(LoadKey(tText));
}
