// Converts a 3-vector of angles from degrees to radians into pOut and returns pOut.

struct Vector3
{
    float fX;   // 0x00
    float fY;   // 0x04
    float fZ;   // 0x08
};

// 0x0000000140FEC1B0
Vector3* sub_0000000140FEC1B0(Vector3* pOut, const Vector3* pDegrees)
{
    const float fDegreesToRadians = 0.017453292f;
    pOut->fX = pDegrees->fX * fDegreesToRadians;
    pOut->fY = pDegrees->fY * fDegreesToRadians;
    pOut->fZ = pDegrees->fZ * fDegreesToRadians;
    return pOut;
}
