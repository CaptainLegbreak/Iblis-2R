struct sub_0000000140FA6900_Target
{
    unsigned char aUnknown00[0x10];
    int nType;
    unsigned char aUnknown14[0x50];
    float fValue;
};

struct sub_0000000140FA6900_Control
{
    unsigned char aUnknown000[0x1CC];
    float fValue;
    unsigned char aUnknown1D0[0x68];
    sub_0000000140FA6900_Target* pTarget;
};

float sub_00000001400C7050(float fValue);   // 0x00000001400C7050
void sub_0000000140FA7D20(sub_0000000140FA6900_Control* pControl);   // 0x0000000140FA7D20

// 0x0000000140FA6900
bool sub_0000000140FA6900(sub_0000000140FA6900_Control* pControl)
{
    float fValue = sub_00000001400C7050(pControl->fValue);
    pControl->fValue = fValue;
    sub_0000000140FA6900_Target* pTarget = pControl->pTarget;
    if (pTarget != nullptr)
    {
        switch (pTarget->nType)
        {
        case 3:
        case 4:
        case 5:
            break;
        default:
            return true;
        }
        pTarget->fValue = fValue;
    }
    sub_0000000140FA7D20(pControl);
    return true;
}
