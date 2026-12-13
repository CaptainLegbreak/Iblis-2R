bool sub_0000000140AAB600(void* p);   // 0x0000000140AAB600
struct IPart140AA0FD0
{
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual bool IsReady();
};
struct D2Object140AA0FD0Strc
{
    void* pUnused00;
    char pMember[0x58];
    IPart140AA0FD0** ppParts;
    int nParts;
};

// Ready when every part (checked last to first) is ready and so is the member at +8.
// 0x0000000140AA0FD0
bool sub_0000000140AA0FD0(D2Object140AA0FD0Strc* pObject, void* pUnused)
{
    for (long long i = pObject->nParts - 1; i >= 0; --i)
    {
        if (!pObject->ppParts[i]->IsReady())
        {
            return false;
        }
    }
    if (!sub_0000000140AAB600(pObject->pMember))
    {
        return false;
    }
    return true;
}
