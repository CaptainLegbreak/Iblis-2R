// 0x000000014082E0D0  builds an entry of type 2 around a type-erased value: two handler functions, an id, and the
// value's type gets to see the value before it is released

struct sub_000000014082E0D0_Type
{
    char _unk0x00[0x90];
    void (*pfnOnBind)(void* pValue);   // 0x90
};

struct sub_000000014082E0D0_Value
{
    void* (*pfnManage)(int nOp, sub_000000014082E0D0_Value* pValue, void* pArg);   // 0x00
    char _unk0x08[0x18];
    sub_000000014082E0D0_Type* pType;                                               // 0x20

    void* Get()
    {
        void* (*pfnGet)(int nOp, sub_000000014082E0D0_Value* pValue, void* pArg) = pfnManage;
        return pfnGet(4, this, 0);
    }
    ~sub_000000014082E0D0_Value() { pfnManage(2, this, 0); }
};

struct sub_000000014082E0D0_Entry
{
    void (*pfnHandler)();          // 0x00
    unsigned long long nType;      // 0x08  only the low byte is set
    char _unk0x10[0x8];
    void (*pfnHelper)();           // 0x18
    void* pId;                     // 0x20
};

void sub_000000014083A420();   // 0x000000014083A420
void sub_000000014005F410();   // 0x000000014005F410
void* sub_000000014082D4B0();  // 0x000000014082D4B0

// 0x000000014082E0D0
sub_000000014082E0D0_Entry* sub_000000014082E0D0(sub_000000014082E0D0_Entry* pEntry, sub_000000014082E0D0_Value tValue)
{
    pEntry->nType = 0;
    pEntry->pfnHandler = sub_000000014083A420;
    *(unsigned char*)&pEntry->nType = 2;
    pEntry->pfnHelper = sub_000000014005F410;
    pEntry->pId = sub_000000014082D4B0();
    if (tValue.pType)
    {
        void (*pfnOnBind)(void* pValue) = tValue.pType->pfnOnBind;
        if (pfnOnBind)
        {
            pfnOnBind(tValue.Get());
        }
    }
    return pEntry;
}
