struct sub_00000001406A20D0_Task
{
    virtual ~sub_00000001406A20D0_Task();

    void (*pfnRun)(sub_00000001406A20D0_Task* pTask);   // +0x08
    bool bDeleteAfterRun;                               // +0x10
};

// 0x00000001406A20D0
void sub_00000001406A20D0(sub_00000001406A20D0_Task* pTask)
{
    bool bDelete = pTask->bDeleteAfterRun;
    pTask->pfnRun(pTask);
    if (bDelete)
    {
        delete pTask;
    }
}
