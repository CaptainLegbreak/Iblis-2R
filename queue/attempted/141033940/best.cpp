struct Scalar141033940
{
    float fValue;
    Scalar141033940(float f) : fValue(f) {}
};

// 0x0000000141033940
Scalar141033940 sub_0000000141033940(const Scalar141033940& tA, const Scalar141033940& tB)
{
    return Scalar141033940(tA.fValue > tB.fValue ? tA.fValue : tB.fValue);
}
