int sub_000000014066C850(unsigned char nKind);   // 0x000000014066C850
struct Object_1406777F0;
Object_1406777F0* sub_00000001406777F0();   // 0x00000001406777F0
struct Storage_14068D3C0;
void* sub_000000014068D3C0(int, Storage_14068D3C0*, void*);   // 0x000000014068D3C0
void sub_0000000140063C80();   // 0x0000000140063C80
typedef void (*Callback_00000001407B64C0)();
typedef void* (*Manager_00000001407B64C0)(int, Storage_14068D3C0*, void*);

struct Id_00000001407B64C0
{
    int nValue;
};

union IdSlot_00000001407B64C0
{
    unsigned long long nRaw;
    Id_00000001407B64C0 id;
};

struct Binding_00000001407B64C0
{
    Manager_00000001407B64C0 pfnFirst;    // 0x00
    IdSlot_00000001407B64C0 slot;         // 0x08
    void* pUnused;                        // 0x10
    Callback_00000001407B64C0 volatile pfnSecond;  // 0x18 (volatile keeps the two code-pointer stores in source order)
    void* pContext;                       // 0x20
    Binding_00000001407B64C0(const unsigned char* pKind);
};

// 0x00000001407B64C0
Binding_00000001407B64C0::Binding_00000001407B64C0(const unsigned char* pKind)
{
    int nValue = sub_000000014066C850(*pKind);
    pfnFirst = sub_000000014068D3C0;
    slot.nRaw = 0;
    slot.id.nValue = nValue;
    pfnSecond = sub_0000000140063C80;
    pContext = sub_00000001406777F0();
}
