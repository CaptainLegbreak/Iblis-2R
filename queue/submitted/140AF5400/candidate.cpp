struct Source_140AF5400 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void* Slot3(); };
// 0x0000000140AF5400
void* sub_0000000140AF5400(Source_140AF5400* pSource, void* pUnused, int* pState, int* pResult)
{
    if (*pResult > 0)
        return nullptr;
    if (*pState == 0)
    {
        *pState = 1;
        return nullptr;
    }
    void* pValue = pSource->Slot3();
    *pResult = pValue == nullptr ? 7 : -126;
    return pValue;
}
