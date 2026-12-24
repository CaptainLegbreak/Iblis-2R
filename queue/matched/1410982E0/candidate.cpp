struct Value_1410982E0
{
    long long nKind;                // 0x00
    void* p08;                      // 0x08
    long long n10;                  // 0x10
    long long n18;                  // 0x18
    long long n20;                  // 0x20
    long long n28;                  // 0x28
};

typedef void (*Callback_1410982E0)(void* pTarget, void* pArg, Value_1410982E0* pValue);

struct Owner_1410982E0
{
    void* pVtable;                  // 0x00
    Callback_1410982E0 pfnCallback;      // 0x08
    char aSource[0x28];             // 0x10
    void* pArg;                     // 0x38
    char a40[0x20];                 // 0x40
    void* pTarget;                  // 0x60
};

struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pValue, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

// 0x00000001410982E0
void sub_00000001410982E0(Owner_1410982E0* pOwner)
{
    Value_1410982E0 value;
    value.nKind = 1;
    void* pTarget = pOwner->pTarget;
    Callback_1410982E0 pfnCallback = pOwner->pfnCallback;
    sub_000000014006E5A0((Storage_14006E5A0*)&value, (Storage_14006E5A0*)pOwner->aSource);
    pfnCallback(pTarget, &pOwner->pArg, &value);
}
