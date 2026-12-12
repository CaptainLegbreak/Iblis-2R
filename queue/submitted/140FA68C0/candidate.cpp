struct Object_140FA68C0
{
    char pad0[0x1C8];
    float fScale;          // 0x1C8
    char pad1CC[0x8];
    float fValue;          // 0x1D4
    char pad1D8[0x3F];
    bool bLocked;          // 0x217
};

void sub_0000000140FA3100(Object_140FA68C0* pObject, const float* pValue);   // 0x0000000140FA3100

// 0x0000000140FA68C0
bool sub_0000000140FA68C0(Object_140FA68C0* pObject)
{
    if (!pObject->bLocked)
    {
        float fValue = pObject->fValue * pObject->fScale;
        sub_0000000140FA3100(pObject, &fValue);
    }
    return true;
}
