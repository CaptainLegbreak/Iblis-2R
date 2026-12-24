int sub_000000014066C850(int nKind);   // 0x000000014066C850
// iblis: differs this caller loads the whole int from its argument and passes it on
struct Object_1407BC370;
Object_1407BC370* sub_00000001407BC370();   // 0x00000001407BC370
struct Storage_1407C9260;
void* sub_00000001407C9260(int, Storage_1407C9260*, void*);   // 0x00000001407C9260
void sub_0000000140063C80();   // 0x0000000140063C80
typedef void (*Callback_00000001407B6470)();
typedef void* (*Manager_00000001407B6470)(int, Storage_1407C9260*, void*);

struct Id_00000001407B6470
{
    unsigned char nValue;
};

union IdSlot_00000001407B6470
{
    unsigned long long nRaw;
    Id_00000001407B6470 id;
};

struct Binding_00000001407B6470
{
    Manager_00000001407B6470 pfnFirst;    // 0x00
    IdSlot_00000001407B6470 slot;         // 0x08
    void* pUnused;                        // 0x10
    Callback_00000001407B6470 volatile pfnSecond;  // 0x18 (volatile keeps the two code-pointer stores in source order)
    void* pContext;                       // 0x20
    Binding_00000001407B6470(const int* pKind);
};

// 0x00000001407B6470
Binding_00000001407B6470::Binding_00000001407B6470(const int* pKind)
{
    unsigned char nValue = (unsigned char)sub_000000014066C850(*pKind);
    pfnFirst = sub_00000001407C9260;
    slot.nRaw = 0;
    slot.id.nValue = nValue;
    pfnSecond = sub_0000000140063C80;
    pContext = sub_00000001407BC370();
}
