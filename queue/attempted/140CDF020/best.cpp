struct D2Object140CDF020Strc
{
    char pad0x00[0x57A];
    bool bDisabled;                     // 0x57A
};

void sub_0000000140673A30(D2Object140CDF020Strc* pObject, unsigned long long* pKey);   // 0x0000000140673A30
void sub_000000014066D900(D2Object140CDF020Strc* pObject, unsigned long long* pKey);   // 0x000000014066D900

// 0x0000000140CDF020
void sub_0000000140CDF020(D2Object140CDF020Strc* pObject, unsigned long long* pKey)
{
    if (pObject->bDisabled)
    {
        return;
    }

    if (*pKey != 0x4AE067C6248B6042ull)
    {
        sub_0000000140673A30(pObject, pKey);
    }
    else
    {
        sub_000000014066D900(pObject, pKey);
    }
}
