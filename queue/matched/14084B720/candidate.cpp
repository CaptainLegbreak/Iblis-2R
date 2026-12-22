
// Non-original: an argument passed as a class of one member; only the order of the register loads depends on it.
template<class T> struct Par_E { T n; __forceinline Par_E(T x) : n(x) {} };
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

void* sub_000000014005EDE0(void* pThis, const char* szFormat, ...);   // 0x000000014005EDE0
void sub_000000014084B820(void* pUnused, int nSlot, const char* pName);   // 0x000000014084B820
void sub_000000014084B560(Par_E<void*> pContext, int nSlot, void* pParam);   // 0x000000014084B560
// iblis: differs the same object, seen through the types this unit names

// A string with a 154-character inline buffer.
struct String154_14084B720
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10: top bit set = storage not owned
    char aBuffer[0x9B];                     // 0x18

    String154_14084B720() : pData(aBuffer), nSize(0) { aBuffer[0] = 0; nCapacity = 0x800000000000009Aull; }
    ~String154_14084B720()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

// 0x000000014084B720
void sub_000000014084B720(void* pContext, int nSlot, void* pParam, int nCount)
{
    sub_000000014084B560(pContext, nSlot, pParam);
    for (int i = 0; i < nCount; ++i) {
        String154_14084B720 tName;
        sub_000000014005EDE0(&tName, "%d", i);
        sub_000000014084B820(nullptr, nSlot, tName.pData);
    }
}
