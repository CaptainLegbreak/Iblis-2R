struct Value_1410980B0
{
    long long nKind;                // 0x00
    void* p08;                      // 0x08
    long long n10;                  // 0x10
    long long n18;                  // 0x18
    long long n20;                  // 0x20
    long long n28;                  // 0x28
};

typedef void (*Callback_1410980B0)(void* pTarget, void* pArg, Value_1410980B0* pValue);

struct Owner_1410980B0
{
    void* pVtable;                  // 0x00
    Callback_1410980B0 pfnCallback;      // 0x08
    char aSource[0x28];             // 0x10
    void* pArg;                     // 0x38
    void* pTarget;                  // 0x40
};

struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

// 0x00000001410980B0
void sub_00000001410980B0(Owner_1410980B0* pOwner)
{
    void* pTarget = pOwner->pTarget;
    Callback_1410980B0 pfnCallback = pOwner->pfnCallback;
    Value_1410980B0 value;
    value.nKind = 1;
    sub_000000014006E5A0((Storage_14006E5A0*)((unsigned long long*)&value), (Storage_14006E5A0*)((unsigned long long const*)pOwner->aSource));
    pfnCallback(pTarget, pOwner->pArg, &value);
}
