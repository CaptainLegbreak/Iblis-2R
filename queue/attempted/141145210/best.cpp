// Sets a variant value to a bool: frees the owned string when the value held one, then stores the flag.
struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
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

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A heap string: freed through the engine allocator unless its storage is borrowed (negative capacity).
struct String_141145210
{
    void* pData;                            // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10

    ~String_141145210()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
    static void operator delete(void* p) { GetAllocator()->Free(p); }
};

// A variant value: the string kinds (4 and 5) own a heap string, the bool kind (1) stores the flag in place.
struct Value_141145210
{
    char unk0x00[0x18];
    union
    {
        String_141145210* pString;          // 0x18
        bool bValue;
    };
    int nKind;                              // 0x20

    void SetBool(bool bNew);
};

// 0x0000000141145210
void Value_141145210::SetBool(bool bNew)
{
    if (nKind != 1)
    {
        if ((nKind == 4 || nKind == 5) && pString)
            delete pString;
        nKind = 1;
    }
    bValue = bNew;
}
