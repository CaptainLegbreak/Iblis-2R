struct Value_14111C7E0
{
    long long nKind;                // 0x00
    void* p08;                      // 0x08
    long long n10;                  // 0x10
    long long n18;                  // 0x18
    long long n20;                  // 0x20
    long long n28;                  // 0x28
};

typedef void (*Callback_14111C7E0)(void* pTarget, void* pArg, Value_14111C7E0* pValue);

struct Owner_14111C7E0
{
    void* pVtable;                  // 0x00
    Callback_14111C7E0 pfnCallback;      // 0x08
    char aSource[0x28];             // 0x10
    void* pArg;                     // 0x38
    void* pTarget;                  // 0x40
};

struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0

// 0x000000014111C7E0
void sub_000000014111C7E0(Owner_14111C7E0* pOwner)
{
    void* pTarget = pOwner->pTarget;
    Callback_14111C7E0 pfnCallback = pOwner->pfnCallback;
    Value_14111C7E0 value;
    value.nKind = 1;
    sub_00000001400781C0((Storage_1400781C0*)((unsigned long long*)&value), (Storage_1400781C0*)((unsigned long long const*)pOwner->aSource));
    pfnCallback(pTarget, pOwner->pArg, &value);
}
