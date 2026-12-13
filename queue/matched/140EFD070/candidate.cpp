struct Params_0000000140EFD070
{
    Params_0000000140EFD070() {}
    float fFirst;
    float fSecond;
    float fScale;
    double dTime;
    bool bFlag;
};
struct Object_0000000140EFD070 { char pad0[0x68]; double dTime; };
void sub_0000000140EFD0C0(Object_0000000140EFD070* pObject, Params_0000000140EFD070* pParams);   // 0x0000000140EFD0C0

// 0x0000000140EFD070
void sub_0000000140EFD070(Object_0000000140EFD070* pObject, float fValue)
{
    Params_0000000140EFD070 tParams;
    tParams.fFirst = fValue;
    tParams.fSecond = fValue;
    tParams.bFlag = false;
    tParams.fScale = 1.0f;
    tParams.dTime = fValue + pObject->dTime;
    sub_0000000140EFD0C0(pObject, &tParams);
}
