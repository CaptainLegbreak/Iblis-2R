struct Callback_1411215A0
{
    virtual void Vfunc0();
    virtual void Invoke(int* pValue);
};

struct CallbackHolder_1411215A0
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

    Callback_1411215A0* Get()
    {
        if (*(unsigned char*)&nStorage & 1)
        {
            return (Callback_1411215A0*)(nStorage & ~1ull);
        }
        return (Callback_1411215A0*)this;
    }
};

struct Watcher_1411215A0
{
    char pad0[0x48];    // 0x00
    bool bZeroSeen;     // 0x48
};

// 0x00000001411215A0
void sub_00000001411215A0(Watcher_1411215A0* pWatcher, const int* pValue, void* pUnused3, void* pUnused4, CallbackHolder_1411215A0* pCallback)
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
