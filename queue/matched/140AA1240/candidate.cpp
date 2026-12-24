struct Table_140AA0D80;
struct Table_140AA0E50;
struct Table_140AA0F10;
struct Owner_140AA11D0;
struct Object_140AA12E0;
struct Object140751D10;
struct Object_140AA1240
{
    char unk000[0x128];
    Object_140AA12E0* p128;                 // 0x128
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

extern IAllocator* g_pAllocator; // 0x0000000141E3F510
extern DefaultAllocator g_DefaultAllocator; // 0x0000000141E3F448
extern const char g_000000014169B820[]; // 0x000000014169B820
void sub_0000000140AA0D80(Table_140AA0D80* pTable) noexcept;   // 0x0000000140AA0D80
void sub_0000000140AA0E50(Table_140AA0E50* pTable) noexcept;   // 0x0000000140AA0E50
void sub_0000000140AA0F10(Table_140AA0F10* pTable) noexcept;   // 0x0000000140AA0F10
void sub_0000000140AA11D0(Owner_140AA11D0* pOwner) noexcept;   // 0x0000000140AA11D0
void sub_0000000140AA12E0(void* pUnused, Object_140AA12E0* pObject);   // 0x0000000140AA12E0
void sub_0000000140751D10(Object140751D10* pObject);   // 0x0000000140751D10

// Destroys an object's tables and owned object, and gives its memory back.
// 0x0000000140AA1240
void sub_0000000140AA1240(void* pContext, Object_140AA1240* pObject)
{
    if (!pObject)
        return;
    sub_0000000140AA0D80(reinterpret_cast<Table_140AA0D80*>(pObject->a1A0));
    sub_0000000140AA0E50(reinterpret_cast<Table_140AA0E50*>(pObject->a180));
    sub_0000000140AA0F10(reinterpret_cast<Table_140AA0F10*>(pObject->a158));
    sub_0000000140AA11D0(reinterpret_cast<Owner_140AA11D0*>(pObject->a130));
    if (pObject->p128)
        // the first argument is never read; what the original passes is unknown
        sub_0000000140AA12E0(nullptr, pObject->p128);
    sub_0000000140751D10(reinterpret_cast<Object140751D10*>(pObject));
    IAllocator* pAllocator = g_pAllocator;
    if (!pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = (IAllocator*)&g_DefaultAllocator;
        pAllocator = (IAllocator*)&g_DefaultAllocator;
    }
    pAllocator->Free(pObject);
}
