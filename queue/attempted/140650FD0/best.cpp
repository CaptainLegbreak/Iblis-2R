struct Listener_140650FD0
{
    virtual void Slot0();
    virtual bool OnChanged(int* pValue);
};

struct Holder_140650FD0
{
    unsigned long long nBits;

    bool IsTagged() const { return (*reinterpret_cast<const unsigned char*>(this) & 1) != 0; }

    Listener_140650FD0* Get()
    {
        if (IsTagged())
            return reinterpret_cast<Listener_140650FD0*>(nBits & ~1ull);
        return reinterpret_cast<Listener_140650FD0*>(this);
    }
};

struct Setting_140650FD0
{
    bool Apply(int nValue)
    {
        if (nValue < nMin || nValue > nMax)
            return false;
        this->nValue = nValue;
        if (!tListener.Get())
            return true;
        int nChanged = nValue;
        return tListener.Get()->OnChanged(&nChanged);
    }

    int nMin;                               // 0x00
    int nMax;                               // 0x04
    int nValue;                             // 0x08
    int nUnk0C;
    Holder_140650FD0 tListener;             // 0x10
};

// 0x0000000140650FD0
bool sub_0000000140650FD0(Setting_140650FD0* pSetting, int nValue)
{
    if (pSetting->nValue == nValue)
        return true;
    return pSetting->Apply(nValue);
}
