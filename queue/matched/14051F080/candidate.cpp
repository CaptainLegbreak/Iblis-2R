// 0x000000014051F080
float sub_000000014051F080(int nLevel)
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
