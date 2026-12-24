struct Object_14058BB80
{
    char pad_0000[0x34];            // 0x00
    float fBase;                    // 0x34
    float fValueA;                  // 0x38
    float fValueB;                  // 0x3C
    bool bDirty;                    // 0x40
};

extern float g_00000001418A35B4;   // 0x00000001418A35B4

template <class T>
inline const T& Clamp_14058BB80(const T& value, const T& low, const T& high)
{
    return value < low ? low : (high < value ? high : value);
}

// 0x000000014058BB80
void sub_000000014058BB80(Object_14058BB80* pObject, float* pDelta)
{
    float fValue = *pDelta * 0.1f + pObject->fBase;
    pObject->bDirty = true;
    float fClamped = Clamp_14058BB80(fValue, 0.0f, g_00000001418A35B4);
    pObject->fValueA = fClamped;
    pObject->fValueB = fClamped;
}
