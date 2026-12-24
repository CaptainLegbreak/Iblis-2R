struct ICondition
{
    virtual void Slot0();
    virtual bool IsDone();
};

void Update(void* pThis);   // 0x00000001408B9610

// 0x00000001408B9880
void sub_00000001408B9880(void* pThis, ICondition* pCondition)
{
    while (!pCondition->IsDone())
        Update(pThis);
}
