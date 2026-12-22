// rapidjson internal::Stack::Expand<GenericValue>(1) for the parse stack: creates its allocator on first use, grows
// the capacity by half (at least to fit one more 16-byte value) and reallocates through the shared heap; a zero
// capacity frees the block under the heap's lock instead.
struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
struct Registry_14064ACE0;
void sub_0000000140BBDAF0(Registry_14064ACE0* pRegistry, void* pEntry);   // 0x0000000140BBDAF0
extern void* g_0000000141D0B0F0;   // 0x0000000141D0B0F0
extern _RTL_SRWLOCK g_0000000141D0B0F8;   // 0x0000000141D0B0F8
extern char g_0000000141D0B0D0[];   // 0x0000000141D0B0D0
void* sub_000000014064B670(void* pTable, void* pKey, unsigned long long nValue, int bFlag);   // 0x000000014064B670
// iblis: differs the reallocation takes the full 64-bit size here

struct Object_1407C8F40;
Object_1407C8F40* sub_00000001407C8F40(Object_1407C8F40* pThis);   // 0x00000001407C8F40

struct StackAllocator_1404CD4F0
{
    char cUnused;

    static void* operator new(unsigned long long nSize) throw() { return GetAllocator()->Alloc(nSize, 0x10); }
    static void* Realloc(void* pOld, unsigned long long nOldSize, unsigned long long nNewSize)
    {
        if (!nNewSize)
        {
            AcquireSRWLockExclusive(&g_0000000141D0B0F8);
            sub_0000000140BBDAF0((Registry_14064ACE0*)g_0000000141D0B0F0, pOld);
            ReleaseSRWLockExclusive(&g_0000000141D0B0F8);
            return nullptr;
        }
        return sub_000000014064B670(g_0000000141D0B0D0, pOld, nNewSize, 1);
    }
};

struct Stack_1404CD0E0
{
    StackAllocator_1404CD4F0* pAllocator;       // 0x00
    StackAllocator_1404CD4F0* pOwnAllocator;    // 0x08
    char* pStack;                               // 0x10
    char* pStackTop;                            // 0x18
    char* pStackEnd;                            // 0x20
    unsigned long long nInitialCapacity;        // 0x28

    unsigned long long GetSize() const { return pStackTop - pStack; }
    unsigned long long GetCapacity() const { return pStackEnd - pStack; }
    void Resize(unsigned long long nNewCapacity)
    {
        const unsigned long long nSize = GetSize();
        pStack = static_cast<char*>(pAllocator->Realloc(pStack, GetCapacity(), nNewCapacity));
        pStackTop = pStack + nSize;
        pStackEnd = pStack + nNewCapacity;
    }
};

// 0x00000001404CD4F0
void sub_00000001404CD4F0(Stack_1404CD0E0* pStack)
{
    unsigned long long nNewCapacity;
    char* pOld;
    if (!pStack->pStack)
    {
        pOld = nullptr;
        if (!pStack->pAllocator)
        {
            // new StackAllocator: 0x1407C8F40 is its out-of-line constructor, which returns the object
            void* pMemory = StackAllocator_1404CD4F0::operator new(sizeof(StackAllocator_1404CD4F0));
            StackAllocator_1404CD4F0* pAllocator = pMemory ? reinterpret_cast<StackAllocator_1404CD4F0*>(sub_00000001407C8F40(static_cast<Object_1407C8F40*>(pMemory))) : nullptr;
            pStack->pOwnAllocator = pStack->pAllocator = pAllocator;
            pOld = pStack->pStack;
        }
        nNewCapacity = pStack->nInitialCapacity;
    }
    else
    {
        pOld = pStack->pStack;
        nNewCapacity = pStack->pStackEnd - pOld;
        nNewCapacity += (nNewCapacity + 1) / 2;
    }
    char* pTop = pStack->pStackTop;
    unsigned long long nNewSize = (unsigned long long)(pTop - pOld) + 0x10;
    if (nNewCapacity < nNewSize)
        nNewCapacity = nNewSize;
    const unsigned long long nSize = pTop - pOld;
    char* pNew = static_cast<char*>(pStack->pAllocator->Realloc(pOld, 0, nNewCapacity));
    pStack->pStack = pNew;
    pStack->pStackTop = pNew + nSize;
    pStack->pStackEnd = pNew + nNewCapacity;
}
