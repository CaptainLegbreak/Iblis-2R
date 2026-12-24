struct Params_0000000140E78D40
{
    Params_0000000140E78D40() {}
    float fFirst;
    float fSecond;
    float fScale;
    double dTime;
    bool bFlag;
};
struct Object_0000000140E78D40 { char pad0[0x68]; double dTime; };
void sub_0000000140E78D90(Object_0000000140E78D40* pObject, Params_0000000140E78D40* pParams);   // 0x0000000140E78D90

// 0x0000000140E78D40
void sub_0000000140E78D40(Object_0000000140E78D40* pObject, float fValue)
{
    Params_0000000140E78D40 tParams;
    tParams.fFirst = fValue;
    tParams.fSecond = fValue;
    tParams.bFlag = false;
    tParams.fScale = 1.0f;
    tParams.dTime = fValue + pObject->dTime;
    sub_0000000140E78D90(pObject, &tParams);
}
