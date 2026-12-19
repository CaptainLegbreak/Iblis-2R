// Scalar deleting destructor: frees the string at +0x58, destroys the member at +0x18, then frees the object through
// the default allocator when bit 0 of the flags is set.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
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

struct String_140C218F0
{
    void* pData;                // 0x00
    void* pUnk08;               // 0x08
    long long nCapacity;        // 0x10, negative when the data is not owned
};

// The string's destructor, inlined.
__forceinline void String_Destroy(String_140C218F0* pString)
{
    if (pString->nCapacity >= 0)
    {
        void* pData = pString->pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
}

struct Object_140C218F0
{
    const void* pVtbl;                          // 0x00
    char aUnk08[0x10];                          // 0x08
    char tMember[0x40];                         // 0x18, a tagged slot
    String_140C218F0 tString;                   // 0x58
};

extern const char g_000000014178D9D8[];   // 0x000000014178D9D8
struct TaggedSlot14008DC40;
void sub_000000014008DC40(TaggedSlot14008DC40* pSlot);   // 0x000000014008DC40

// 0x0000000140C218F0
Object_140C218F0* sub_0000000140C218F0(Object_140C218F0* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_000000014178D9D8;
    String_Destroy(&pObject->tString);
    sub_000000014008DC40((TaggedSlot14008DC40*)pObject->tMember);
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
