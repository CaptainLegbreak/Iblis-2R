struct Target_14091D500
{
    void** pVtbl;
};

typedef void* (*Fn_14091D500)(Target_14091D500* pTarget, void* pFirst, void* pSecond, int nThird, int nFourth, void* pFifth);

struct Holder_14091D500
{
    char pad0[0x10];
    Target_14091D500* pTarget;   // 0x10
};

struct Data_14091D500
{
    char pad0[0x10];
    char aBody[1];               // 0x10
};

struct Owner_14091D500
{
    char pad0[0xF0];
    void* pFirst;                // 0xF0
    Data_14091D500* pData;       // 0xF8
};

// 0x000000014091D500
void* sub_000000014091D500(Owner_14091D500* pOwner, Holder_14091D500* pHolder)
{
    Target_14091D500* pTarget = pHolder->pTarget;
    return ((Fn_14091D500)pTarget->pVtbl[0x100 / 8])(pTarget, pOwner->pFirst, nullptr, 0, 1, pOwner->pData->aBody);
}
