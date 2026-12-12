struct sub_0000000140711DD0_Task
{
    virtual ~sub_0000000140711DD0_Task();

    void (*pfnRun)(sub_0000000140711DD0_Task* pTask);   // +0x08
    bool bDeleteAfterRun;                               // +0x10
};

// 0x0000000140711DD0
void sub_0000000140711DD0(sub_0000000140711DD0_Task* pTask)
{
    bool bDelete = pTask->bDeleteAfterRun;
    pTask->pfnRun(pTask);
    if (bDelete)
    {
        delete pTask;
    }
}
