class Task_00000001404A2250
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Run();   // vtable slot 3

    char pad8[0xC];
    int nState;
    void* pResult;
    void* pPending;
    char pad28[0x2F0 - 0x28];
    bool bRunning;
};
// 0x00000001404A2250
void sub_00000001404A2250(Task_00000001404A2250* pTask)
{
    bool bStart = pTask->nState == 1 || pTask->nState == 3;
    if (pTask->nState == 2)
    {
        if (!pTask->pPending) return;
        bStart = true;
    }
    else if (pTask->nState == 3 && !pTask->pResult)
    {
        bStart = true;
    }
    if (bStart)
    {
        pTask->bRunning = true;
        pTask->Run();
    }
}
