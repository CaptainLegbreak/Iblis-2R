struct Table_140B1AC50;
struct Table_140B1AD20;
struct Table_140B1ADE0;
struct Owner_140B1B0A0;
struct Object_140B1B1B0;
struct Object1407C2850;
struct Object_140B1B110
{
    char unk000[0x128];
    Object_140B1B1B0* p128;                 // 0x128
    char a130[0x28];                        // 0x130
    char a158[0x28];                        // 0x158
    char a180[0x20];                        // 0x180
    char a1A0[0x20];                        // 0x1A0
};

struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct DefaultAllocator { const void* pVtbl; };

extern IAllocator* g_pAllocator; // 0x0000000141F2E780
extern DefaultAllocator g_DefaultAllocator; // 0x0000000141F2E6B8
extern const char g_0000000141788AB8[]; // 0x0000000141788AB8
void sub_0000000140B1AC50(Table_140B1AC50* pTable) noexcept;   // 0x0000000140B1AC50
void sub_0000000140B1AD20(Table_140B1AD20* pTable) noexcept;   // 0x0000000140B1AD20
void sub_0000000140B1ADE0(Table_140B1ADE0* pTable) noexcept;   // 0x0000000140B1ADE0
void sub_0000000140B1B0A0(Owner_140B1B0A0* pOwner) noexcept;   // 0x0000000140B1B0A0
void sub_0000000140B1B1B0(void* pUnused, Object_140B1B1B0* pObject);   // 0x0000000140B1B1B0
void sub_00000001407C2850(Object1407C2850* pObject);   // 0x00000001407C2850

// Destroys an object's tables and owned object, and gives its memory back.
// 0x0000000140B1B110
void sub_0000000140B1B110(void* pContext, Object_140B1B110* pObject)
{
    if (!pObject)
        return;
    sub_0000000140B1AC50(reinterpret_cast<Table_140B1AC50*>(pObject->a1A0));
    sub_0000000140B1AD20(reinterpret_cast<Table_140B1AD20*>(pObject->a180));
    sub_0000000140B1ADE0(reinterpret_cast<Table_140B1ADE0*>(pObject->a158));
    sub_0000000140B1B0A0(reinterpret_cast<Owner_140B1B0A0*>(pObject->a130));
    if (pObject->p128)
        // the first argument is never read; what the original passes is unknown
        sub_0000000140B1B1B0(nullptr, pObject->p128);
    sub_00000001407C2850(reinterpret_cast<Object1407C2850*>(pObject));
    IAllocator* pAllocator = g_pAllocator;
    if (!pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = (IAllocator*)&g_DefaultAllocator;
        pAllocator = (IAllocator*)&g_DefaultAllocator;
    }
    pAllocator->Free(pObject);
}
