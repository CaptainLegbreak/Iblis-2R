class Listener_140D120C0
{
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5();
    virtual void Notify(void* pEvent);
};

struct Owner_140D120C0
{
    char pad_0000[0x188];           // 0x000
    Listener_140D120C0** ppListeners;   // 0x188
    unsigned long long nCount;      // 0x190
};

// 0x0000000140D120C0
void sub_0000000140D120C0(Owner_140D120C0* pOwner, void* pEvent)
{
    Listener_140D120C0** ppEnd = pOwner->ppListeners + pOwner->nCount;
    for (Listener_140D120C0** ppItem = pOwner->ppListeners; ppItem != ppEnd; ++ppItem)
    {
        (*ppItem)->Notify(pEvent);
    }
}
