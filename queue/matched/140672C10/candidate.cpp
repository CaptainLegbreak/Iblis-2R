int sub_000000014066C850(int nKind);   // 0x000000014066C850
// iblis: differs this caller loads the whole int from its argument and passes it on
struct Object_1405BA420;
Object_1405BA420* sub_00000001405BA420();   // 0x00000001405BA420
struct Storage_1405CEA80;
void* sub_00000001405CEA80(int, Storage_1405CEA80*, void*);   // 0x00000001405CEA80
void sub_0000000140063C80();   // 0x0000000140063C80
typedef void (*Callback_0000000140672C10)();
typedef void* (*Manager_0000000140672C10)(int, Storage_1405CEA80*, void*);

struct Id_0000000140672C10
{
    unsigned char nValue;
};

union IdSlot_0000000140672C10
{
    unsigned long long nRaw;
    Id_0000000140672C10 id;
};

struct Binding_0000000140672C10
{
    Manager_0000000140672C10 pfnFirst;    // 0x00
    IdSlot_0000000140672C10 slot;         // 0x08
    void* pUnused;                        // 0x10
    Callback_0000000140672C10 volatile pfnSecond;  // 0x18 (volatile keeps the two code-pointer stores in source order)
    void* pContext;                       // 0x20
    Binding_0000000140672C10(const int* pKind);
};

// 0x0000000140672C10
Binding_0000000140672C10::Binding_0000000140672C10(const int* pKind)
{
    unsigned char nValue = (unsigned char)sub_000000014066C850(*pKind);
    pfnFirst = sub_00000001405CEA80;
    slot.nRaw = 0;
    slot.id.nValue = nValue;
    pfnSecond = sub_0000000140063C80;
    pContext = sub_00000001405BA420();
}
