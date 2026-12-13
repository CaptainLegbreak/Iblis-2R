struct D2Object1410D3D70Strc
{
    int n0;                             // 0x00
    int n4;                             // 0x04
};

// 0x00000001410D3D70
void sub_00000001410D3D70(D2Object1410D3D70Strc* pObject, int nValue)
{
    pObject->n0 = (nValue << 2) | 1;
    pObject->n4 = 0;
}
