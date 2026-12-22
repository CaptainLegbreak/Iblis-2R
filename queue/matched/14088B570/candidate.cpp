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
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern char g_0000000141D0B978[];   // 0x0000000141D0B978
void sub_0000000140980580(void* pTarget, void* pSource);   // 0x0000000140980580
void sub_0000000140986F80(void* pObject);   // 0x0000000140986F80
void sub_00000001408554B0(void* pObject);   // 0x00000001408554B0
struct Object_00000001409A2FA0;
void sub_0000000140855A40(Object_00000001409A2FA0* pThis);   // 0x0000000140855A40

struct Settings_14088B570
{
    char aData[0xB0];

    __forceinline ~Settings_14088B570() { sub_0000000140855A40(reinterpret_cast<Object_00000001409A2FA0*>(this)); }
};

struct Member_14088B570
{
    void* p00;

    __forceinline ~Member_14088B570()
    {
        sub_0000000140986F80(this);
        sub_00000001408554B0(this);
    }
};

struct Object_14088B570
{
    Settings_14088B570 tSettings;           // 0x00
    Member_14088B570 tMember;               // 0xB0

    __forceinline ~Object_14088B570() { sub_0000000140980580(this, g_0000000141D0B978); }
};

// Destroys an object and frees it with the global allocator; a null pointer is ignored.
// 0x000000014088B570
void sub_000000014088B570(void* pUnused, Object_14088B570* pObject)
{
    if (pObject)
    {
        pObject->~Object_14088B570();
        GetAllocator()->Free(pObject);
    }
}
