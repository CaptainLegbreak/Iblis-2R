int sub_00000001406DC480(int nKind);   // 0x00000001406DC480
// iblis: differs this caller loads the whole int from its argument and passes it on
struct Object_140629D90;
Object_140629D90* sub_0000000140629D90();   // 0x0000000140629D90
struct Storage_14063E3F0;
void* sub_000000014063E3F0(int, Storage_14063E3F0*, void*);   // 0x000000014063E3F0
void sub_000000014005F410();   // 0x000000014005F410
typedef void (*Callback_00000001406E2840)();
typedef void* (*Manager_00000001406E2840)(int, Storage_14063E3F0*, void*);

struct Id_00000001406E2840
{
    unsigned char nValue;
};

union IdSlot_00000001406E2840
{
    unsigned long long nRaw;
    Id_00000001406E2840 id;
};

struct Binding_00000001406E2840
{
    Manager_00000001406E2840 pfnFirst;    // 0x00
    IdSlot_00000001406E2840 slot;         // 0x08
    void* pUnused;                        // 0x10
    Callback_00000001406E2840 volatile pfnSecond;  // 0x18 (volatile keeps the two code-pointer stores in source order)
    void* pContext;                       // 0x20
    Binding_00000001406E2840(const int* pKind);
};

// 0x00000001406E2840
Binding_00000001406E2840::Binding_00000001406E2840(const int* pKind)
{
    unsigned char nValue = (unsigned char)sub_00000001406DC480(*pKind);
    pfnFirst = sub_000000014063E3F0;
    slot.nRaw = 0;
    slot.id.nValue = nValue;
    pfnSecond = sub_000000014005F410;
    pContext = sub_0000000140629D90();
}
