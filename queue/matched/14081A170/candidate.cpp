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

extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern char g_0000000141C1C7A8[];   // 0x0000000141C1C7A8
struct Owner_14090DE10;
struct Target_14090D9E0
{
    void sub_000000014090D9E0(Owner_14090DE10* pOwner);   // 0x000000014090D9E0
};
struct Owner_1409143E0;
void sub_00000001409143E0(Owner_1409143E0* pThis);   // 0x00000001409143E0
void sub_00000001407E4300(void* pObject);   // 0x00000001407E4300
struct Object_0000000140930360;
void sub_00000001407E4890(Object_0000000140930360* pThis);   // 0x00000001407E4890

struct Settings_14081A170
{
    char aData[0xB0];

    __forceinline ~Settings_14081A170() { sub_00000001407E4890(reinterpret_cast<Object_0000000140930360*>(this)); }
};

struct Member_14081A170
{
    void* p00;

    __forceinline ~Member_14081A170()
    {
        sub_00000001409143E0((Owner_1409143E0*)this);
        sub_00000001407E4300(this);
    }
};

struct Object_14081A170
{
    Settings_14081A170 tSettings;           // 0x00
    Member_14081A170 tMember;               // 0xB0

    __forceinline ~Object_14081A170() { ((Target_14090D9E0*)this)->sub_000000014090D9E0((Owner_14090DE10*)g_0000000141C1C7A8); }
};

// Destroys an object and frees it with the global allocator; a null pointer is ignored.
// 0x000000014081A170
void sub_000000014081A170(void* pUnused, Object_14081A170* pObject)
{
    if (pObject)
    {
        pObject->~Object_14081A170();
        GetAllocator()->Free(pObject);
    }
}
