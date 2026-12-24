struct Object_140F22590
{
    char pad0[0x1C8];
    float fScale;          // 0x1C8
    char pad1CC[0x8];
    float fValue;          // 0x1D4
    char pad1D8[0x3F];
    bool bLocked;          // 0x217
};

void SetMaximum(Object_140F22590* pObject, const float* pValue);   // 0x0000000140F1EDD0

// 0x0000000140F22590
bool sub_0000000140F22590(Object_140F22590* pObject)
{
    if (!pObject->bLocked)
    {
        float fValue = pObject->fValue * pObject->fScale;
        SetMaximum(pObject, &fValue);
    }
    return true;
}
