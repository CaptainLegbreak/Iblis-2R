struct Object_1405FA9B0
{
    char pad_0000[0x34];            // 0x00
    float fBase;                    // 0x34
    float fValueA;                  // 0x38
    float fValueB;                  // 0x3C
    bool bDirty;                    // 0x40
};

extern float g_0000000141992594;   // 0x0000000141992594

template <class T>
inline const T& Clamp_1405FA9B0(const T& value, const T& low, const T& high)
{
    return value < low ? low : (high < value ? high : value);
}

// 0x00000001405FA9B0
void sub_00000001405FA9B0(Object_1405FA9B0* pObject, float* pDelta)
{
    float fValue = *pDelta * 0.1f + pObject->fBase;
    pObject->bDirty = true;
    float fClamped = Clamp_1405FA9B0(fValue, 0.0f, g_0000000141992594);
    pObject->fValueA = fClamped;
    pObject->fValueB = fClamped;
}
