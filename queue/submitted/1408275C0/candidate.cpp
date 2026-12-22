int sub_00000001406DC480(unsigned char nKind);   // 0x00000001406DC480
struct Object_1406E7420;
Object_1406E7420* sub_00000001406E7420();   // 0x00000001406E7420
struct Storage_1406FCFF0;
void* sub_00000001406FCFF0(int, Storage_1406FCFF0*, void*);   // 0x00000001406FCFF0
void sub_000000014005F410();   // 0x000000014005F410
typedef void (*Callback_00000001408275C0)();
typedef void* (*Manager_00000001408275C0)(int, Storage_1406FCFF0*, void*);

struct Id_00000001408275C0
{
    int nValue;
};

union IdSlot_00000001408275C0
{
    unsigned long long nRaw;
    Id_00000001408275C0 id;
};

struct Binding_00000001408275C0
{
    Manager_00000001408275C0 pfnFirst;    // 0x00
    IdSlot_00000001408275C0 slot;         // 0x08
    void* pUnused;                        // 0x10
    Callback_00000001408275C0 volatile pfnSecond;  // 0x18 (volatile keeps the two code-pointer stores in source order)
    void* pContext;                       // 0x20
    Binding_00000001408275C0(const unsigned char* pKind);
};

// 0x00000001408275C0
Binding_00000001408275C0::Binding_00000001408275C0(const unsigned char* pKind)
{
    int nValue = sub_00000001406DC480(*pKind);
    pfnFirst = sub_00000001406FCFF0;
    slot.nRaw = 0;
    slot.id.nValue = nValue;
    pfnSecond = sub_000000014005F410;
    pContext = sub_00000001406E7420();
}
