// iblis: std:c++17

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
__forceinline void Free_14078ACB0(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}
typedef void* (*Realloc_0000000140FBD9C0)(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern Realloc_0000000140FBD9C0 g_0000000141CF8050;   // 0x0000000141CF8050
void* sub_0000000140771CE0(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771CE0
__forceinline void* Realloc_14078ACB0(void* pMemory, unsigned long long nSize, unsigned long long nAlign)
{
    if (nSize == 0)
    {
        if (pMemory)
            Free_14078ACB0(pMemory);
        return nullptr;
    }
    if (g_0000000141CF8050)
        return g_0000000141CF8050(pMemory, nSize, nAlign, 0);
    return sub_0000000140771CE0(pMemory, nSize, nAlign, 0);
}
struct Place {};
inline void* operator new(unsigned long long, void* pWhere, Place) noexcept { return pWhere; }
extern int g_0000000141C48F60;   // 0x0000000141C48F60
// The position of an array element.
struct Index
{
    int nValue;
};
template <class T>
struct Array_14078ACB0
{
    T* pData;                       // 0x00
    unsigned int nSize;             // 0x08
    unsigned int nCapacity;         // 0x0C

    __forceinline T& operator[](const Index& t) { return pData[static_cast<unsigned int>(t.nValue)]; }
    __forceinline bool Grow(unsigned int nCount)
    {
        void* const pNew = Realloc_14078ACB0(pData, static_cast<unsigned long long>(nCount) * sizeof(T), 8);
        if (!pNew)
            return false;
        pData = static_cast<T*>(pNew);
        nCapacity = nCount;
        return true;
    }
    static __forceinline unsigned int Bigger(const unsigned int& n) { return n + n / 2 + 8; }
    static __forceinline unsigned int Next(const unsigned int& n) { return n + 1; }
    // Makes room for one more; false when the storage can't grow.
    __forceinline bool Room(unsigned int nNewSize)
    {
        unsigned int nNewCapacity;
        const unsigned int& n = nNewSize;   // non-original: read through a reference, so that the sum below stays a value of its own
        if (!n)
            nNewCapacity = 8;
        else
        {
            nNewCapacity = n + n / 2 + 8;
            if (nNewCapacity < n)
                return false;
        }        return Grow(nNewCapacity);
    }
    __forceinline Index Add()
    {
        const unsigned int nIndex = nSize;
        if (nIndex >= nCapacity && !Room(nIndex + 1))
            return (*(Index*)&g_0000000141C48F60);
        nSize = nIndex + 1;
        new (pData + nIndex, Place()) T();
        return Index{ static_cast<int>(nIndex) };
    }
};

#include <atomic>
struct Object_14078ACB0
{
    virtual ~Object_14078ACB0();
    virtual void Destroy();
    std::atomic<int> nRefs;                 // 0x08

    __forceinline void AddRef() { ++nRefs; }
    __forceinline void Release()
    {
        if (nRefs-- == 1)
            Destroy();
    }
};
struct Ref_14078ACB0
{
    Object_14078ACB0* p;

    __forceinline Ref_14078ACB0() : p(nullptr) {}
    __forceinline void Set(Object_14078ACB0* pNew)
    {
        if (pNew != p)
        {
            if (pNew)
                pNew->AddRef();
            Object_14078ACB0* const pOld = p;
            p = pNew;
            if (pOld)
                pOld->Release();
        }
    }
};
struct Callback_14078ACB0
{
    void* pContext;                         // 0x00
    void (*pfn)(void* pContext);            // 0x08

    __forceinline Callback_14078ACB0() : pContext(nullptr), pfn(nullptr) {}
    __forceinline Callback_14078ACB0& operator=(const Callback_14078ACB0& t)
    {
        pfn = t.pfn;
        pContext = t.pContext;
        return *this;
    }
};
struct Waiting_14078ACB0
{
    Ref_14078ACB0 tObject;                          // 0x00
    Callback_14078ACB0 tCallback;                   // 0x08
};
struct Queue_14078ACB0
{
    char aUnknown00[0x54];
    unsigned int nBusy;                     // 0x54
    Array_14078ACB0<Waiting_14078ACB0> tWaiting;            // 0x58

    void Call(Object_14078ACB0* pObject, const Callback_14078ACB0& tCallback);
};

// Calls back at once, || keeps the call for later while the queue is busy.
// 0x000000014078ACB0
void Queue_14078ACB0::Call(Object_14078ACB0* pObject, const Callback_14078ACB0& tCallback)
{
    if (nBusy <= 0)
    {
        tCallback.pfn(tCallback.pContext);
        return;
    }
    const Index tIndex = tWaiting.Add();
    if (tIndex.nValue == g_0000000141C48F60)
        return;
    tWaiting[tIndex].tObject.Set(pObject);
    tWaiting[tIndex].tCallback = tCallback;
}
