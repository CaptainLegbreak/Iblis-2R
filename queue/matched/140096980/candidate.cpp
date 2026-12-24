// A callable kept inline, or on the heap with bit 0 of its first word set.
struct Callable_140096980
{
    virtual void Slot0();
    virtual int Invoke(const int* pValue);
};
struct Function_140096980
{
    union
    {
        unsigned long long nTagged;
        char aInline[0x28];
    };
    __forceinline Callable_140096980* Get()
    {
        if (*reinterpret_cast<unsigned char*>(this) & 1)
            return reinterpret_cast<Callable_140096980*>(nTagged & ~1ull);
        return reinterpret_cast<Callable_140096980*>(this);
    }
};
struct Setting_0000000140093760
{
    char unk0x00[0xC];
    int nValue;                         // 0x0C
    char unk0x10[0xB8];
    Function_140096980 tTransform;      // 0xC8
    Function_140096980 tValidate;       // 0xF0
};
__forceinline void Set_140096980(Setting_0000000140093760* pSetting, int nValue)
{
    Function_140096980* pTransform = &pSetting->tTransform;
    int nValid = pSetting->tValidate.Get()->Invoke(&nValue);
    pSetting->nValue = pTransform->Get()->Invoke(&nValid);
}

unsigned char sub_000000014086AE60(unsigned long long* pVideoMemory, bool* pFlag);   // 0x000000014086AE60
bool sub_00000001400A62C0(bool);                // 0x00000001400A62C0
Setting_0000000140093760* sub_0000000140094EB0();      // 0x0000000140094EB0
Setting_0000000140093760* sub_0000000140094F40();      // 0x0000000140094F40
void sub_0000000140096810(int nQuality);        // 0x0000000140096810

// Picks default graphics settings from the detected hardware: the quality tier (0..3, or 5 when forced) and the
// texture level from video memory (more than 4 GB: 2, more than 2 GB: 1, else 0).
// 0x0000000140096980
void sub_0000000140096980()
{
    unsigned long long nVideoMemory = 0;
    int nQuality;
    {
        bool bFlag = false;
        nQuality = sub_000000014086AE60(&nVideoMemory, &bFlag) - 1;
    }
    if (nQuality < 0)
        nQuality = 0;
    else if (nQuality > 3)
        nQuality = 3;
    if (sub_00000001400A62C0(false))
        nQuality = 5;
    Setting_0000000140093760* pQuality = sub_0000000140094EB0();
    Set_140096980(pQuality, nQuality);
    sub_0000000140096810(nQuality);
    if (nVideoMemory > 0x100000000ull)
    {
        Setting_0000000140093760* pTextures = sub_0000000140094F40();
        Set_140096980(pTextures, 2);
    }
    else if (nVideoMemory > 0x80000000ull)
    {
        Setting_0000000140093760* pTextures = sub_0000000140094F40();
        Set_140096980(pTextures, 1);
    }
    else
    {
        Setting_0000000140093760* pTextures = sub_0000000140094F40();
        Set_140096980(pTextures, 0);
    }
}
