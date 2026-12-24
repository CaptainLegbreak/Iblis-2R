struct Value_141097A60
{
    long long nKind;                // 0x00
    void* p08;                      // 0x08
    long long n10;                  // 0x10
    long long n18;                  // 0x18
    long long n20;                  // 0x20
    long long n28;                  // 0x28
};

typedef void (*Callback_141097A60)(void* pTarget, void* pArg, Value_141097A60* pValue);

struct Owner_141097A60
{
    void* pVtable;                  // 0x00
    Callback_141097A60 pfnCallback;      // 0x08
    char aSource[0x28];             // 0x10
    void* pArg;                     // 0x38
    char a40[0x18];                 // 0x40
    void* pTarget;                  // 0x58
};

struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pValue, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

// 0x0000000141097A60
void sub_0000000141097A60(Owner_141097A60* pOwner)
{
    Value_141097A60 value;
    value.nKind = 1;
    void* pTarget = pOwner->pTarget;
    Callback_141097A60 pfnCallback = pOwner->pfnCallback;
    sub_000000014006E5A0((Storage_14006E5A0*)&value, (Storage_14006E5A0*)pOwner->aSource);
    pfnCallback(pTarget, &pOwner->pArg, &value);
}
