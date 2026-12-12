struct ICondition
{
    virtual void Slot0();
    virtual bool IsDone();
};

void sub_000000014092ABE0(void* pThis);   // 0x000000014092ABE0

// 0x000000014092AE50
void sub_000000014092AE50(void* pThis, ICondition* pCondition)
{
    while (!pCondition->IsDone())
        sub_000000014092ABE0(pThis);
}
