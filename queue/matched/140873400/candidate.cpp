int sub_0000000140870230(int nKind);   // 0x0000000140870230
struct Object_140875BF0;
Object_140875BF0* sub_0000000140875BF0();   // 0x0000000140875BF0
struct Storage_140884BC0;
void* sub_0000000140884BC0(int, Storage_140884BC0*, void*);   // 0x0000000140884BC0
void sub_0000000140063C80();   // 0x0000000140063C80
typedef void (*Callback_0000000140873400)();
typedef void* (*Manager_0000000140873400)(int, Storage_140884BC0*, void*);

struct Id_0000000140873400
{
    int nValue;
};

union IdSlot_0000000140873400
{
    unsigned long long nRaw;
    Id_0000000140873400 id;
};

struct Binding_0000000140873400
{
    Manager_0000000140873400 pfnFirst;    // 0x00
    IdSlot_0000000140873400 slot;         // 0x08
    void* pUnused;                        // 0x10
    Callback_0000000140873400 volatile pfnSecond;  // 0x18 (volatile keeps the two code-pointer stores in source order)
    void* pContext;                       // 0x20
    Binding_0000000140873400(const int* pKind);
};

// 0x0000000140873400
Binding_0000000140873400::Binding_0000000140873400(const int* pKind)
{
    int nValue = sub_0000000140870230(*pKind);
    pfnFirst = sub_0000000140884BC0;
    slot.nRaw = 0;
    slot.id.nValue = nValue;
    pfnSecond = sub_0000000140063C80;
    pContext = sub_0000000140875BF0();
}
