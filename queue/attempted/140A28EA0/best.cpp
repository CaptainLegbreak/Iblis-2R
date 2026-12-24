bool sub_0000000140A317B0(void* p);   // 0x0000000140A317B0
struct IPart140A28EA0
{
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual bool IsReady();
};
struct D2Object140A28EA0Strc
{
    void* pUnused00;
    char pMember[0x48];
    IPart140A28EA0** ppParts;
    int nParts;
};

// Ready when every part (checked last to first) is ready and so is the member at +8.
// 0x0000000140A28EA0
bool sub_0000000140A28EA0(D2Object140A28EA0Strc* pObject, void* pUnused)
{
    for (int i = pObject->nParts - 1; i >= 0; --i)
    {
        if (!pObject->ppParts[i]->IsReady())
        {
            return false;
        }
    }
    if (!sub_0000000140A317B0(pObject->pMember))
    {
        return false;
    }
    return true;
}
