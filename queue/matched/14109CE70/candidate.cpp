struct Callback_14109CE70
{
    virtual void Vfunc0();
    virtual void Invoke(int* pValue);
};

struct CallbackHolder_14109CE70
{
    unsigned long long nStorage;    // 0x00

    bool IsSet() const
    {
        if (*(unsigned char*)&nStorage & 1)
        {
            return (nStorage & ~1ull) != 0;
        }
        return true;
    }

    Callback_14109CE70* Get()
    {
        if (*(unsigned char*)&nStorage & 1)
        {
            return (Callback_14109CE70*)(nStorage & ~1ull);
        }
        return (Callback_14109CE70*)this;
    }
};

struct Watcher_14109CE70
{
    char pad0[0x48];    // 0x00
    bool bZeroSeen;     // 0x48
};

// 0x000000014109CE70
void sub_000000014109CE70(Watcher_14109CE70* pWatcher, const int* pValue, void* pUnused3, void* pUnused4, CallbackHolder_14109CE70* pCallback)
{
    if (*pValue == 0)
    {
        pWatcher->bZeroSeen = true;
    }
    if (pCallback->IsSet())
    {
        int nValue = *pValue;
        pCallback->Get()->Invoke(&nValue);
    }
}
