struct Callable_14116DB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Dispatch(void* pArg, Callable_14116DB00* pSelf);
};

struct Owner_14116DB00
{
    void* p0;                       // 0x00
    Callable_14116DB00* pObj;       // 0x08
    char pad10[0x08];
    void* pField;                   // 0x18
};

// 0x000000014116DB00
void sub_000000014116DB00(Owner_14116DB00* pThis)
{
    pThis->pObj->Dispatch(pThis->pField, pThis->pObj);
}
