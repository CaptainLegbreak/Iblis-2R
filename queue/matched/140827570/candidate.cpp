int sub_00000001406DC480(int nKind);   // 0x00000001406DC480
// iblis: differs this caller loads the whole int from its argument and passes it on
struct Object_14082D4B0;
Object_14082D4B0* sub_000000014082D4B0();   // 0x000000014082D4B0
struct Storage_14083A420;
void* sub_000000014083A420(int, Storage_14083A420*, void*);   // 0x000000014083A420
void sub_000000014005F410();   // 0x000000014005F410
typedef void (*Callback_0000000140827570)();
typedef void* (*Manager_0000000140827570)(int, Storage_14083A420*, void*);

struct Id_0000000140827570
{
    unsigned char nValue;
};

union IdSlot_0000000140827570
{
    unsigned long long nRaw;
    Id_0000000140827570 id;
};

struct Binding_0000000140827570
{
    Manager_0000000140827570 pfnFirst;    // 0x00
    IdSlot_0000000140827570 slot;         // 0x08
    void* pUnused;                        // 0x10
    Callback_0000000140827570 volatile pfnSecond;  // 0x18 (volatile keeps the two code-pointer stores in source order)
    void* pContext;                       // 0x20
    Binding_0000000140827570(const int* pKind);
};

// 0x0000000140827570
Binding_0000000140827570::Binding_0000000140827570(const int* pKind)
{
    unsigned char nValue = (unsigned char)sub_00000001406DC480(*pKind);
    pfnFirst = sub_000000014083A420;
    slot.nRaw = 0;
    slot.id.nValue = nValue;
    pfnSecond = sub_000000014005F410;
    pContext = sub_000000014082D4B0();
}
