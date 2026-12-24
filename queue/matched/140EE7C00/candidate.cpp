struct Vector3_140EE7C00
{
    float x;
    float y;
    float z;
};

struct Value_140EE7C00
{
    int nType;                   // 0x00
    char pad04[0x7C];
    Vector3_140EE7C00 vValue;    // 0x80
};

void sub_0000000140E83BE0(Value_140EE7C00* pValue);   // 0x0000000140E83BE0

// Builds a value holding a three-float vector (type 4).
// 0x0000000140EE7C00
Value_140EE7C00* sub_0000000140EE7C00(Value_140EE7C00* pValue, const Vector3_140EE7C00* pVector)
{
    sub_0000000140E83BE0(pValue);
    pValue->vValue = *pVector;
    pValue->nType = 4;
    return pValue;
}
