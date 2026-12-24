// Source by chat 2r-l9k4 (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.
struct Range_1409A2FF0
{
    void* p00;                      // 0x00
    unsigned long long nOffset;     // 0x08
    unsigned long long n10;         // 0x10
};
struct Result_1409A2FF0
{
    char nError;                    // 0x00
};
struct Interface_1409A2FF0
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
    virtual void Slot40(); virtual void Slot41(); virtual void Slot42(); virtual void Slot43();
    virtual void Slot44();
    virtual Result_1409A2FF0 Query(const Range_1409A2FF0* pRange, unsigned long long* pResult);   // slot 45
};
struct Object_1409A2FF0
{
    char aUnk00[0x78];
    unsigned int nStride;           // 0x78
    char aUnk7C[0x88 - 0x7C];
    unsigned long long nBase;       // 0x88
    char aUnk90[0xB8 - 0x90];
    Interface_1409A2FF0* pInterface;    // 0xB8
    Range_1409A2FF0 tRange;         // 0xC0
    unsigned long long nLimit;      // 0xD8
};

// 0x00000001409A2FF0
bool sub_00000001409A2FF0(Object_1409A2FF0* pObject, unsigned long long* pFirst, unsigned long long* pSecond, unsigned long long nIndex)
{
    unsigned long long nOffset = pObject->nStride * nIndex;
    Range_1409A2FF0 tRange = pObject->tRange;
    tRange.nOffset = nOffset;
    if (pObject->nBase + nOffset > pObject->nLimit)
        return false;
    unsigned long long nResult;
    if (pObject->pInterface->Query(&tRange, &nResult).nError != 0)
        return false;
    *pFirst = 0;
    *pSecond = nResult;
    return true;
}
