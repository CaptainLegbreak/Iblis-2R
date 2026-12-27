struct Source_141321F90
{
    virtual void Slot0();
    virtual void* Slot1(unsigned long long nSize);
    virtual void Release(void* pItem);
    virtual void* Slot3(int (*pfnRun)(), int nFlags);
};
extern Source_141321F90* g_0000000141D21388;   // 0x0000000141D21388
extern bool g_0000000141D205DA;   // 0x0000000141D205DA
extern void* g_0000000141D21390;   // 0x0000000141D21390
int sub_00000001413221F0();   // 0x00000001413221F0


// Takes the message source and starts the thread that serves it. 0 when it runs.
// 0x0000000141321540
int sub_0000000141321540(Source_141321F90* pSource)
{
    if (!pSource)
        return 1;
    g_0000000141D21388 = pSource;
    void* pThread = pSource->Slot3(sub_00000001413221F0, 0);
    g_0000000141D205DA = true;
    g_0000000141D21390 = pThread;
    if (!g_0000000141D21390)
        return 7;
    return 0;
}
