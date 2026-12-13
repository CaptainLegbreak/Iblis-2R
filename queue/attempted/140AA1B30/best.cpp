bool sub_0000000140AAB600(void* p);   // 0x0000000140AAB600
struct IPart140AA1B30
{
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual bool IsReady();
};
struct D2Object140AA1B30Strc
{
    void* pUnused00;
    char pMember[0x38];
    IPart140AA1B30** ppParts;
    int nParts;
};

// Ready when every part (checked last to first) is ready and so is the member at +8.
// 0x0000000140AA1B30
bool sub_0000000140AA1B30(D2Object140AA1B30Strc* pObject, void* pUnused)
{
    for (int i = pObject->nParts - 1; i >= 0; --i)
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
