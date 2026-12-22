// A callable kept inline, or on the heap with bit 0 of its first word set.
struct Callable_1400A73A0
{
    virtual void Slot0();
    virtual int Invoke(const int* pValue);
};
struct Function_1400A73A0
{
    union
    {
        unsigned long long nTagged;
        char aInline[0x28];
    };
    __forceinline Callable_1400A73A0* Get()
    {
        if (*reinterpret_cast<unsigned char*>(this) & 1)
            return reinterpret_cast<Callable_1400A73A0*>(nTagged & ~1ull);
        return reinterpret_cast<Callable_1400A73A0*>(this);
    }
};
struct Setting_00000001400A4060
{
    char unk0x00[0xC];
    int nValue;                         // 0x0C
    char unk0x10[0xB8];
    Function_1400A73A0 tTransform;      // 0xC8
    Function_1400A73A0 tValidate;       // 0xF0
};
__forceinline void Set_1400A73A0(Setting_00000001400A4060* pSetting, int nValue)
{
    Function_1400A73A0* pTransform = &pSetting->tTransform;
    int nValid = pSetting->tValidate.Get()->Invoke(&nValue);
    pSetting->nValue = pTransform->Get()->Invoke(&nValid);
}

unsigned char sub_00000001408DC360(unsigned long long* pVideoMemory, bool* pFlag);   // 0x00000001408DC360
bool sub_00000001400BD230(bool);                // 0x00000001400BD230
Setting_00000001400A4060* sub_00000001400A57B0();      // 0x00000001400A57B0
Setting_00000001400A4060* sub_00000001400A5840();      // 0x00000001400A5840
void sub_00000001400A7230(int nQuality);        // 0x00000001400A7230

// Picks default graphics settings from the detected hardware: the quality tier (0..3, or 5 when forced) and the
// texture level from video memory (more than 4 GB: 2, more than 2 GB: 1, else 0).
// 0x00000001400A73A0
void sub_00000001400A73A0()
{
    unsigned long long nVideoMemory = 0;
    int nQuality;
    {
        bool bFlag = false;
        nQuality = sub_00000001408DC360(&nVideoMemory, &bFlag) - 1;
    }
    if (nQuality < 0)
        nQuality = 0;
    else if (nQuality > 3)
        nQuality = 3;
    if (sub_00000001400BD230(false))
        nQuality = 5;
    Setting_00000001400A4060* pQuality = sub_00000001400A57B0();
    Set_1400A73A0(pQuality, nQuality);
    sub_00000001400A7230(nQuality);
    if (nVideoMemory > 0x100000000ull)
    {
        Setting_00000001400A4060* pTextures = sub_00000001400A5840();
        Set_1400A73A0(pTextures, 2);
    }
    else if (nVideoMemory > 0x80000000ull)
    {
        Setting_00000001400A4060* pTextures = sub_00000001400A5840();
        Set_1400A73A0(pTextures, 1);
    }
    else
    {
        Setting_00000001400A4060* pTextures = sub_00000001400A5840();
        Set_1400A73A0(pTextures, 0);
    }
}
