extern "C" long _InterlockedDecrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedDecrement)

struct D2Control140CA8300Strc
{
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Destroy();
    virtual void DeleteThis();
    long nUses;                         // 0x08
    long nWeaks;                        // 0x0C
};

struct D2Shared140CA8300Strc
{
    void* pObject;                      // 0x00
    D2Control140CA8300Strc* pControl;   // 0x08
};

struct D2Object140CA8300Strc
{
    char pad0x00[0x10];
    D2Shared140CA8300Strc tShared;      // 0x10
};

void sub_0000000140CA7240(D2Shared140CA8300Strc* pShared);   // 0x0000000140CA7240

// 0x0000000140CA8300
void sub_0000000140CA8300(D2Object140CA8300Strc* pObject)
{
    sub_0000000140CA7240(&pObject->tShared);
    D2Control140CA8300Strc* pControl = pObject->tShared.pControl;
    if (pControl)
    {
        if (_InterlockedDecrement(&pControl->nUses) == 0)
        {
            pControl->Destroy();
            if (_InterlockedDecrement(&pControl->nWeaks) == 0)
            {
                pControl->DeleteThis();
            }
        }
    }
}
