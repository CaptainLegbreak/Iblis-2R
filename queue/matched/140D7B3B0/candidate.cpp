extern const char g_00000001417A6FB8[];   // 0x00000001417A6FB8
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
extern void* PerformanceDecreaseUpdate_default_instance_;   // 0x0000000141DEB8F8
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct VirtualBase_140D7B3B0
{
    virtual ~VirtualBase_140D7B3B0() {}
};

struct Message_140D7B3B0
{
    const void* pVtbl;
    void* pUnknown;
    unsigned long long n10;
    VirtualBase_140D7B3B0* p18;
    VirtualBase_140D7B3B0* p20;
    VirtualBase_140D7B3B0* p28;
    VirtualBase_140D7B3B0* p30;
    VirtualBase_140D7B3B0* p38;
};

// 0x0000000140D7B3B0
void sub_0000000140D7B3B0(Message_140D7B3B0* pThis)
{
    // non-original: vtable store written in both branches so it hoists right after the default-instance compare.
    if (pThis != PerformanceDecreaseUpdate_default_instance_)
    {
        pThis->pVtbl = (char*)g_00000001417A6FB8;
        delete pThis->p18;
        delete pThis->p20;
        delete pThis->p28;
        delete pThis->p30;
        delete pThis->p38;
    }
    else
    {
        pThis->pVtbl = (char*)g_00000001417A6FB8;
    }
    sub_0000000140A7CCF0(&pThis->pUnknown);
    pThis->pVtbl = g_000000014176C5F0;
}
