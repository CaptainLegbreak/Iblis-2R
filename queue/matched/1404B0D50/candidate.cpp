// 0x00000001404B0D50
float sub_00000001404B0D50(int nLevel)
{
    float fScale = 1.0f;
    switch (nLevel)
    {
    case 0:
        fScale = 0.25f;
        break;
    case 1:
        fScale = 0.5f;
        break;
    case 2:
        fScale = 0.75f;
        break;
    }

    return fScale;
}
