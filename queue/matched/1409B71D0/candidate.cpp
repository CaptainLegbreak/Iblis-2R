struct sub_00000001409B71D0Ref
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release();
};

struct sub_00000001409B71D0Obj
{
    char pad0[8];
    sub_00000001409B71D0Ref* p8;
    sub_00000001409B71D0Ref* p10;
    char pad18[8];
    sub_00000001409B71D0Ref* p20;
    void* p28;
};

struct sub_00000001409B71D0Pool
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(sub_00000001409B71D0Obj* pObj);
};

struct sub_00000001409B71D0Mgr
{
    char pad0[0x10];
    sub_00000001409B71D0Pool* pPool;
    char pad18[0x2D0 - 0x18];
    char list2D0[8];
};

struct Pool_1409AC740;
struct Block_1409AC740;
void sub_00000001409AC740(Pool_1409AC740* pPool, Block_1409AC740* pBlock);   // 0x00000001409AC740

// 0x00000001409B71D0
void sub_00000001409B71D0(sub_00000001409B71D0Mgr* pMgr, sub_00000001409B71D0Obj* pObj)
{
    if (!pObj)
        return;
    if (pObj->p28)
        sub_00000001409AC740((Pool_1409AC740*)pMgr->list2D0, (Block_1409AC740*)&pObj->p20);
    if (pObj->p8)
    {
        pObj->p8->Release();
        pObj->p8 = nullptr;
    }
    pMgr->pPool->Free(pObj);
}
