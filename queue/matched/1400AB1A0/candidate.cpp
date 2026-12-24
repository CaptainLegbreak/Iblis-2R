// A callable kept inline, or on the heap with bit 0 of its first word set.
struct Callable_1400AB1A0
{
    virtual void Slot0();
    virtual int Invoke(const int* pValue);
};
struct Function_1400AB1A0
{
    union
    {
        unsigned long long nTagged;
        char aInline[0x28];
    };
    __forceinline Callable_1400AB1A0* Get()
    {
        if (*reinterpret_cast<unsigned char*>(this) & 1)
            return reinterpret_cast<Callable_1400AB1A0*>(nTagged & ~1ull);
        return reinterpret_cast<Callable_1400AB1A0*>(this);
    }
};
struct Setting_00000001400A4060
{
    char unk0x00[0xC];
    int nValue;                         // 0x0C
    char unk0x10[0xB8];
    Function_1400AB1A0 tTransform;      // 0xC8
    Function_1400AB1A0 tValidate;       // 0xF0
};
__forceinline void Set_1400AB1A0(Setting_00000001400A4060* pSetting, int nValue)
{
    Function_1400AB1A0* pTransform = &pSetting->tTransform;
    int nValid = pSetting->tValidate.Get()->Invoke(&nValue);
    pSetting->nValue = pTransform->Get()->Invoke(&nValid);
}

bool sub_00000001400BD230(bool);                // 0x00000001400BD230
Setting_00000001400A4060* sub_00000001400A95C0();      // 0x00000001400A95C0
Setting_00000001400A4060* sub_00000001400A91F0();      // 0x00000001400A91F0
Setting_00000001400A4060* sub_00000001400AA240();      // 0x00000001400AA240
Setting_00000001400A4060* sub_00000001400AA370();      // 0x00000001400AA370

// Presets four settings when 0x1400BD230 says so.
// 0x00000001400AB1A0
void sub_00000001400AB1A0()
{
    if (!sub_00000001400BD230(false))
        return;
    Setting_00000001400A4060* pFirst = sub_00000001400A95C0();
    Set_1400AB1A0(pFirst, 1);
    Setting_00000001400A4060* pSecond = sub_00000001400A91F0();
    Set_1400AB1A0(pSecond, 3);
    Setting_00000001400A4060* pThird = sub_00000001400AA240();
    Set_1400AB1A0(pThird, 1);
    Setting_00000001400A4060* pFourth = sub_00000001400AA370();
    Set_1400AB1A0(pFourth, 1);
}
