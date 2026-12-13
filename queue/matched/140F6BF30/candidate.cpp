struct Vector3_140F6BF30
{
    float x;
    float y;
    float z;
};

struct Value_140F6BF30
{
    int nType;                   // 0x00
    char pad04[0x7C];
    Vector3_140F6BF30 vValue;    // 0x80
};

void sub_0000000140F07F10(Value_140F6BF30* pValue);   // 0x0000000140F07F10

// Builds a value holding a three-float vector (type 4).
// 0x0000000140F6BF30
Value_140F6BF30* sub_0000000140F6BF30(Value_140F6BF30* pValue, const Vector3_140F6BF30* pVector)
{
    sub_0000000140F07F10(pValue);
    pValue->vValue = *pVector;
    pValue->nType = 4;
    return pValue;
}
