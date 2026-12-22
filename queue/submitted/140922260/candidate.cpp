#include <atomic>
// 0x0000000140922260  locks a weak reference and reads the referenced object's value (0 if it is gone)


struct sub_0000000140922260_RefCount
{
    virtual void Unknown00() = 0;
    virtual void Unknown08() = 0;
    virtual void Destroy() = 0;      // 0x10
    virtual void DeleteThis() = 0;   // 0x18
    std::atomic<int> nUses;             // 0x08
    std::atomic<int> nWeaks;            // 0x0C

    bool IncrefNz()
    {
        int nCount;
        do
        {
            nCount = nUses.load();
            if (nCount == 0)
            {
                return false;
            }
        } while (!nUses.compare_exchange_strong(nCount, nCount + 1));
        return true;
    }
    void Decwref()
    {
        if (nWeaks.fetch_sub(1) - 1 == 0)
        {
            DeleteThis();
        }
    }
    void Decref()
    {
        if ((nUses.fetch_sub(1) - 1) == 0)
        {
            Destroy();
            Decwref();
        }
    }
};

struct sub_0000000140922260_Object
{
    char _unk0x00[0x8];
    int nValue;   // 0x08
};

struct sub_0000000140922260_Weak
{
    sub_0000000140922260_Object* pObject;     // 0x00
    sub_0000000140922260_RefCount* pRep;      // 0x08
};

// 0x0000000140922260
int sub_0000000140922260(sub_0000000140922260_Weak* pWeak)
{
    int nValue = 0;
    sub_0000000140922260_RefCount* pRep = pWeak->pRep;
    if (pRep && pRep->IncrefNz())
    {
        sub_0000000140922260_Object* pObject = pWeak->pObject;
        if (pObject)
        {
            nValue = pObject->nValue;
        }
        pRep->Decref();
    }
    return nValue;
}
