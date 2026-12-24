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

struct Shared_140E7B850
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};
struct Ref_140E7B850
{
    Shared_140E7B850* p;                    // 0x00
    __forceinline Ref_140E7B850(const Ref_140E7B850& tOther) : p(tOther.p)
    {
        if (p)
            _InterlockedIncrement(&p->nRefs);
    }
};
struct Buffer_14077C8A0
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};
struct Array_140775090
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};
bool sub_00000001407736C0(Buffer_14077C8A0* pArrayArg, unsigned int nCount);   // 0x00000001407736C0
bool sub_0000000140775090(Array_140775090* pArray, unsigned int nCount);   // 0x0000000140775090
bool sub_0000000140E7AE80(Array_140775090* pArray, unsigned int nSize);   // 0x0000000140E7AE80
inline bool Reallocate(Buffer_14077C8A0* p, unsigned int n) { return sub_00000001407736C0(p, n); }
inline bool Reallocate(Array_140775090* p, unsigned int n) { return sub_0000000140775090(p, n); }

template <class B, class T>
struct Array_140E79310 : B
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
struct Target_140E7B850;
void sub_0000000140E7B850(Target_140E7B850* pTarget, const Ref_140E7B850* pRef);   // 0x0000000140E7B850

struct Lock_140E79310
{
    CRITICAL_SECTION* pLock;
    __forceinline Lock_140E79310(CRITICAL_SECTION* p) : pLock(p) { EnterCriticalSection(pLock); }
    __forceinline ~Lock_140E79310() { LeaveCriticalSection(pLock); }
};
struct Events_140E79310
{
    char unk000[0x108];
    // Read without the lock while others set it: 0x140E79090 loads it twice in a row (+0x1F and +0x28) with nothing
    // between the two, so the field is volatile.
    unsigned int volatile nReady;           // 0x108
    CRITICAL_SECTION tLock;                 // 0x110
    Array_140E79310<Buffer_14077C8A0, unsigned int> tMasks;      // 0x138
    Array_140E79310<Array_140775090, Ref_140E7B850> tWaiting;    // 0x148

    bool sub_0000000140E79310(Target_140E7B850* pTarget, const Ref_140E7B850& tRef, unsigned int nMask);
};

// Runs at once when the wanted bits are ready, and otherwise queues the reference with its mask.
// 0x0000000140E79310
bool Events_140E79310::sub_0000000140E79310(Target_140E7B850* pTarget, const Ref_140E7B850& tRef, unsigned int nMask)
{
    if ((nReady & nMask) != nMask)
    {
        Lock_140E79310 tScope(&tLock);
        if ((nReady & nMask) != nMask)
        {
            tMasks.Add(nMask);
            tWaiting.Add(tRef);
            if (tMasks.nSize != tWaiting.nSize)
            {
                const unsigned int nCount = tWaiting.nSize < tMasks.nSize ? tWaiting.nSize : tMasks.nSize;
                tMasks.Resize(nCount);
                sub_0000000140E7AE80(&tWaiting, nCount);
            }
            return false;
        }
    }
    sub_0000000140E7B850(pTarget, &tRef);
    return true;
}
