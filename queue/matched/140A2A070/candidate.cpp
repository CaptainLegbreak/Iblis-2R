struct sub_0000000140A2A070Ref
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release();
};

struct sub_0000000140A2A070Obj
{
    char pad0[8];
    sub_0000000140A2A070Ref* p8;
    sub_0000000140A2A070Ref* p10;
    char pad18[8];
    sub_0000000140A2A070Ref* p20;
    void* p28;
};

struct sub_0000000140A2A070Pool
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(sub_0000000140A2A070Obj* pObj);
};

struct sub_0000000140A2A070Mgr
{
    char pad0[0x10];
    sub_0000000140A2A070Pool* pPool;
    char pad18[0x2D0 - 0x18];
    char list2D0[8];
};

// 0x0000000140A2A070
void sub_0000000140A2A070(sub_0000000140A2A070Mgr* pMgr, sub_0000000140A2A070Obj* pObj)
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
