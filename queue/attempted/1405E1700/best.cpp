struct Listener_1405E1700
{
    virtual void Slot0();
    virtual bool OnChanged(int* pValue);
};

struct Holder_1405E1700
{
    unsigned long long nBits;

    bool IsTagged() const { return (*reinterpret_cast<const unsigned char*>(this) & 1) != 0; }

    Listener_1405E1700* Get()
    {
        if (IsTagged())
            return reinterpret_cast<Listener_1405E1700*>(nBits & ~1ull);
        return reinterpret_cast<Listener_1405E1700*>(this);
    }
};

struct Setting_1405E1700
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
    Holder_1405E1700 tListener;             // 0x10
};

// 0x00000001405E1700
bool sub_00000001405E1700(Setting_1405E1700* pSetting, int nValue)
{
    if (pSetting->nValue == nValue)
        return true;
    return pSetting->Apply(nValue);
}
