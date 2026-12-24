// Source by chat 2r-whbo (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.
// Packs twelve float parameters into the device's 0x1C-byte fixed-point block (eight 16-bit values scaled by 50000,
// two 32-bit values scaled by 10000, two plain 16-bit values) and sets it as property 1 on the target's interface.

struct Params_1409A67C0
{
    short aScaled[8];                       // 0x00
    unsigned int nScaledA;                  // 0x10
    unsigned int nScaledB;                  // 0x14
    short nPlainA;                          // 0x18
    short nPlainB;                          // 0x1A
};

struct Interface_1409A67C0
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27();
    virtual void Slot28(); virtual void Slot29(); virtual void Slot30(); virtual void Slot31();
    virtual void Slot32(); virtual void Slot33(); virtual void Slot34(); virtual void Slot35();
    virtual void Slot36(); virtual void Slot37(); virtual void Slot38(); virtual void Slot39();
    virtual void SetProperty(int nId, int nSize, const void* pData);   // 0x140
};

struct Target_1409A67C0
{
    char pad00[0x28];
    Interface_1409A67C0* pInterface;        // 0x28
};

// 0x00000001409A67C0
void sub_00000001409A67C0(void* pThis, Target_1409A67C0* pTarget, const float* pValues)
{
    Interface_1409A67C0* pInterface = pTarget->pInterface;
    if (!pInterface)
        return;
    Params_1409A67C0 tParams;
    for (int i = 0; i < 8; ++i)
        tParams.aScaled[i] = (short)(pValues[i] * 50000.0f);
    tParams.nScaledA = (unsigned int)(pValues[9] * 10000.0f);
    tParams.nScaledB = (unsigned int)(pValues[8] * 10000.0f);
    tParams.nPlainA = (short)pValues[10];
    tParams.nPlainB = (short)pValues[11];
    pInterface->SetProperty(1, sizeof(tParams), &tParams);
}
