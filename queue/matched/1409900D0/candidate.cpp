struct Target_1409900D0
{
    void** pVtbl;
};

typedef void* (*Fn_1409900D0)(Target_1409900D0* pTarget, void* pFirst, void* pSecond, int nThird, int nFourth, void* pFifth);

struct Holder_1409900D0
{
    char pad0[0x10];
    Target_1409900D0* pTarget;   // 0x10
};

struct Data_1409900D0
{
    char pad0[0x10];
    char aBody[1];               // 0x10
};

struct Owner_1409900D0
{
    char pad0[0xF0];
    void* pFirst;                // 0xF0
    Data_1409900D0* pData;       // 0xF8
};

// 0x00000001409900D0
void* sub_00000001409900D0(Owner_1409900D0* pOwner, Holder_1409900D0* pHolder)
{
    Target_1409900D0* pTarget = pHolder->pTarget;
    return ((Fn_1409900D0)pTarget->pVtbl[0x100 / 8])(pTarget, pOwner->pFirst, nullptr, 0, 1, pOwner->pData->aBody);
}
