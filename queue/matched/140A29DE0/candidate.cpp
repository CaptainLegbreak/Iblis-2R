struct sub_0000000140A29DE0Ref
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release();
};

struct sub_0000000140A29DE0Obj
{
    char pad0[8];
    sub_0000000140A29DE0Ref* p8;
    sub_0000000140A29DE0Ref* p10;
    char pad18[8];
    sub_0000000140A29DE0Ref* p20;
    void* p28;
};

struct sub_0000000140A29DE0Pool
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(sub_0000000140A29DE0Obj* pObj);
};

struct sub_0000000140A29DE0Mgr
{
    char pad0[0x10];
    sub_0000000140A29DE0Pool* pPool;
    char pad18[0x2D0 - 0x18];
    char list2D0[8];
};

struct Pool_140A1F350;
struct Block_140A1F350;
void sub_0000000140A1F350(Pool_140A1F350* pPool, Block_140A1F350* pBlock);   // 0x0000000140A1F350

// 0x0000000140A29DE0
void sub_0000000140A29DE0(sub_0000000140A29DE0Mgr* pMgr, sub_0000000140A29DE0Obj* pObj)
{
    if (!pObj)
        return;
    if (pObj->p28)
        sub_0000000140A1F350((Pool_140A1F350*)pMgr->list2D0, (Block_140A1F350*)&pObj->p20);
    if (pObj->p8)
    {
        pObj->p8->Release();
        pObj->p8 = nullptr;
    }
    pMgr->pPool->Free(pObj);
}
