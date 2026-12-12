struct Scalar141033920
{
    float fValue;
    Scalar141033920(float f) : fValue(f) {}
};

// 0x0000000141033920
Scalar141033920 sub_0000000141033920(const Scalar141033920& tA, const Scalar141033920& tB)
{
    return Scalar141033920(tA.fValue < tB.fValue ? tA.fValue : tB.fValue);
}
