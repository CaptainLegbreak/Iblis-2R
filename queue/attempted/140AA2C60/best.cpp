bool sub_0000000140AAB600(void* p);   // 0x0000000140AAB600
struct IPart140AA2C60
{
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual bool IsReady();
};
struct D2Object140AA2C60Strc
{
    void* pUnused00;
    char pMember[0x48];
    IPart140AA2C60** ppParts;
    int nParts;
};

// Ready when every part (checked last to first) is ready and so is the member at +8.
// 0x0000000140AA2C60
bool sub_0000000140AA2C60(D2Object140AA2C60Strc* pObject, void* pUnused)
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
