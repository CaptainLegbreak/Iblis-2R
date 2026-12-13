struct Vector3_140FB4540
{
    float fX;                               // 0x00
    float fY;                               // 0x04
    float fZ;                               // 0x08
};

// 0x0000000140FB4540
Vector3_140FB4540* sub_0000000140FB4540(Vector3_140FB4540* pResult, const Vector3_140FB4540* pFrom, const Vector3_140FB4540* pTo, const float* pT)
{
    const float fT = *pT;
    pResult->fX = (pTo->fX - pFrom->fX) * fT + pFrom->fX;
    pResult->fY = (pTo->fY - pFrom->fY) * fT + pFrom->fY;
    pResult->fZ = (pTo->fZ - pFrom->fZ) * fT + pFrom->fZ;
    return pResult;
}
