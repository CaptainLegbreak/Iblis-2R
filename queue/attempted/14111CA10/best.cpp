struct Value_14111CA10
{
    long long nKind;                // 0x00
    void* p08;                      // 0x08
    long long n10;                  // 0x10
    long long n18;                  // 0x18
    long long n20;                  // 0x20
    long long n28;                  // 0x28
};

typedef void (*Callback_14111CA10)(void* pTarget, void* pArg, Value_14111CA10* pValue);

struct Owner_14111CA10
{
    void* pVtable;                  // 0x00
    Callback_14111CA10 pfnCallback;      // 0x08
    char aSource[0x28];             // 0x10
    char aArg[0x8];                 // 0x38
    char pad_0040[0x20];            // 0x40
    void* pTarget;                  // 0x60
};

void sub_00000001400781C0(Value_14111CA10* pValue, void* pSource);   // 0x00000001400781C0

// 0x000000014111CA10
void sub_000000014111CA10(Owner_14111CA10* pOwner)
{
    void* pTarget = pOwner->pTarget;
    Callback_14111CA10 pfnCallback = pOwner->pfnCallback;
    Value_14111CA10 value;
    value.nKind = 1;
    sub_00000001400781C0(&value, pOwner->aSource);
    void* pArg = pOwner->aArg;
    pfnCallback(pTarget, pArg, &value);
}
