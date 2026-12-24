struct sub_00000001409B7460Ref
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release();
};

struct sub_00000001409B7460Obj
{
    char pad0[8];
    sub_00000001409B7460Ref* p8;
    sub_00000001409B7460Ref* p10;
    char pad18[8];
    sub_00000001409B7460Ref* p20;
    void* p28;
};

struct sub_00000001409B7460Pool
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(sub_00000001409B7460Obj* pObj);
};

struct sub_00000001409B7460Mgr
{
    char pad0[0x10];
    sub_00000001409B7460Pool* pPool;
    char pad18[0x2D0 - 0x18];
    char list2D0[8];
};

// 0x00000001409B7460
void sub_00000001409B7460(sub_00000001409B7460Mgr* pMgr, sub_00000001409B7460Obj* pObj)
{
    if (!pObj)
        return;

    if (pObj->p10)
    {
        pObj->p10->Release();
        pObj->p10 = nullptr;
    }
    if (pObj->p8)
    {
        pObj->p8->Release();
        pObj->p8 = nullptr;
    }
    pMgr->pPool->Free(pObj);
}
