extern const char g_00000001416B9A38[];   // 0x00000001416B9A38
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
extern void* PerformanceDecreaseUpdate_default_instance_;   // 0x0000000141CFC6C8
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

struct VirtualBase_140CF70E0
{
    virtual ~VirtualBase_140CF70E0() {}
};

struct Message_140CF70E0
{
    const void* pVtbl;
    void* pUnknown;
    unsigned long long n10;
    VirtualBase_140CF70E0* p18;
    VirtualBase_140CF70E0* p20;
    VirtualBase_140CF70E0* p28;
    VirtualBase_140CF70E0* p30;
    VirtualBase_140CF70E0* p38;
};

// 0x0000000140CF70E0
void sub_0000000140CF70E0(Message_140CF70E0* pThis)
{
    // non-original: vtable store written in both branches so it hoists right after the default-instance compare.
    if (pThis != PerformanceDecreaseUpdate_default_instance_)
    {
        pThis->pVtbl = (char*)g_00000001416B9A38;
        delete pThis->p18;
        delete pThis->p20;
        delete pThis->p28;
        delete pThis->p30;
        delete pThis->p38;
    }
    else
    {
        pThis->pVtbl = (char*)g_00000001416B9A38;
    }
    sub_0000000140A02FE0(&pThis->pUnknown);
    pThis->pVtbl = g_000000014167F0C8;
}
