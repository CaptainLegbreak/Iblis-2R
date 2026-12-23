extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)
typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
} CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

struct Shared_140EFFB80
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};
struct Ref_140EFFB80
{
    Shared_140EFFB80* p;                    // 0x00
    __forceinline Ref_140EFFB80(const Ref_140EFFB80& tOther) : p(tOther.p)
    {
        if (p)
            _InterlockedIncrement(&p->nRefs);
    }
};
struct Buffer_1407ED9C0
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};
struct Array_1407E61B0
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};
bool sub_00000001407E47E0(Buffer_1407ED9C0* pArrayArg, unsigned int nCount);   // 0x00000001407E47E0
bool sub_00000001407E61B0(Array_1407E61B0* pArray, unsigned int nCount);   // 0x00000001407E61B0
bool sub_0000000140EFF1B0(Array_1407E61B0* pArray, unsigned int nSize);   // 0x0000000140EFF1B0
inline bool Reallocate(Buffer_1407ED9C0* p, unsigned int n) { return sub_00000001407E47E0(p, n); }
inline bool Reallocate(Array_1407E61B0* p, unsigned int n) { return sub_00000001407E61B0(p, n); }

template <class B, class T>
struct Array_140EFD640 : B
{
    __forceinline bool Grow(unsigned int nNew)
    {
        unsigned int nGrow;
        if (!nNew)
            nGrow = 8;
        else
        {
            nGrow = nNew + 8 + (nNew >> 1);
            if (nGrow < nNew)
                return false;
        }
        return Reallocate(this, nGrow);
    }
    __forceinline bool Add(const T& tValue)
    {
        const unsigned int nIndex = this->nSize;
        const unsigned int nNew = nIndex + 1;
        if (nIndex >= this->nCapacity && !Grow(nNew))
            return false;
        this->nSize = nNew;
        void* pSlot = (T*)this->pData + nIndex;
        if (pSlot)
            new (pSlot) T(tValue);
        return true;
    }
    __forceinline bool Resize(unsigned int nNew)
    {
        if (nNew > this->nSize)
        {
            if (!this->nCapacity)
            {
                if (!Reallocate(this, nNew))
                    return false;
            }
            else if (nNew > this->nCapacity && !Grow(nNew))
                return false;
        }
        this->nSize = nNew;
        return true;
    }
};
struct Target_140EFFB80;
void sub_0000000140EFFB80(Target_140EFFB80* pTarget, const Ref_140EFFB80* pRef);   // 0x0000000140EFFB80

struct Lock_140EFD640
{
    CRITICAL_SECTION* pLock;
    __forceinline Lock_140EFD640(CRITICAL_SECTION* p) : pLock(p) { EnterCriticalSection(pLock); }
    __forceinline ~Lock_140EFD640() { LeaveCriticalSection(pLock); }
};
struct Events_140EFD640
{
    char unk000[0x108];
    // Read without the lock while others set it: 0x140EFD3C0 loads it twice in a row (+0x1F and +0x28) with nothing
    // between the two, so the field is volatile.
    unsigned int volatile nReady;           // 0x108
    CRITICAL_SECTION tLock;                 // 0x110
    Array_140EFD640<Buffer_1407ED9C0, unsigned int> tMasks;      // 0x138
    Array_140EFD640<Array_1407E61B0, Ref_140EFFB80> tWaiting;    // 0x148

    bool sub_0000000140EFD640(Target_140EFFB80* pTarget, const Ref_140EFFB80& tRef, unsigned int nMask);
};

// Runs at once when the wanted bits are ready, and otherwise queues the reference with its mask.
// 0x0000000140EFD640
bool Events_140EFD640::sub_0000000140EFD640(Target_140EFFB80* pTarget, const Ref_140EFFB80& tRef, unsigned int nMask)
{
    if ((nReady & nMask) != nMask)
    {
        Lock_140EFD640 tScope(&tLock);
        if ((nReady & nMask) != nMask)
        {
            tMasks.Add(nMask);
            tWaiting.Add(tRef);
            if (tMasks.nSize != tWaiting.nSize)
            {
                const unsigned int nCount = tWaiting.nSize < tMasks.nSize ? tWaiting.nSize : tMasks.nSize;
                tMasks.Resize(nCount);
                sub_0000000140EFF1B0(&tWaiting, nCount);
            }
            return false;
        }
    }
    sub_0000000140EFFB80(pTarget, &tRef);
    return true;
}
