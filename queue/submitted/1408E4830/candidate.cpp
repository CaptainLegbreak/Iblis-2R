int sub_00000001408E1660(int nKind);   // 0x00000001408E1660
struct Object_1408E7020;
Object_1408E7020* sub_00000001408E7020();   // 0x00000001408E7020
struct Storage_1408F5FF0;
void* sub_00000001408F5FF0(int, Storage_1408F5FF0*, void*);   // 0x00000001408F5FF0
void sub_000000014005F410();   // 0x000000014005F410
typedef void (*Callback_00000001408E4830)();
typedef void* (*Manager_00000001408E4830)(int, Storage_1408F5FF0*, void*);

struct Id_00000001408E4830
{
    int nValue;
};

union IdSlot_00000001408E4830
{
    unsigned long long nRaw;
    Id_00000001408E4830 id;
};

struct Binding_00000001408E4830
{
    Manager_00000001408E4830 pfnFirst;    // 0x00
    IdSlot_00000001408E4830 slot;         // 0x08
    void* pUnused;                        // 0x10
    Callback_00000001408E4830 volatile pfnSecond;  // 0x18 (volatile keeps the two code-pointer stores in source order)
    void* pContext;                       // 0x20
    Binding_00000001408E4830(const int* pKind);
};

// 0x00000001408E4830
Binding_00000001408E4830::Binding_00000001408E4830(const int* pKind)
{
    int nValue = sub_00000001408E1660(*pKind);
    pfnFirst = sub_00000001408F5FF0;
    slot.nRaw = 0;
    slot.id.nValue = nValue;
    pfnSecond = sub_000000014005F410;
    pContext = sub_00000001408E7020();
}
