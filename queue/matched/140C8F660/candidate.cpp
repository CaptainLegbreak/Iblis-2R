class Listener_140C8F660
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

struct Owner_140C8F660
{
    char pad_0000[0x180];           // 0x000
    Listener_140C8F660** ppListeners;   // 0x188
    unsigned long long nCount;      // 0x190
};

// 0x0000000140C8F660
void sub_0000000140C8F660(Owner_140C8F660* pOwner, void* pEvent)
{
    Listener_140C8F660** ppEnd = pOwner->ppListeners + pOwner->nCount;
    for (Listener_140C8F660** ppItem = pOwner->ppListeners; ppItem != ppEnd; ++ppItem)
    {
        (*ppItem)->Notify(pEvent);
    }
}
