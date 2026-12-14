struct Child_0000000140DB1680;

struct ChildVtbl_0000000140DB1680
{
    void* slots[0x78 / 8];
    void (*SetColor)(Child_0000000140DB1680* pThis, float fHue, float fSaturation, float fValue);   // 0x78
};

struct Child_0000000140DB1680
{
    ChildVtbl_0000000140DB1680* pVtbl;      // 0x00
};

struct Node_0000000140DB1680
{
    char pad0x00[0x8C];
    float fHue;                             // 0x8C
    float fSaturation;                      // 0x90
    float fValue;                           // 0x94
    char pad0x98[0xE8 - 0x98];
    int nChildren;                          // 0xE8
    char pad0xEC[0x04];
    Child_0000000140DB1680* pChildren[1];   // 0xF0

    int SetColor(float fHue, float fSaturation, float fValue);
};

// Stores the clamped colour, then passes the unclamped values on to every child.
// 0x0000000140DB1680
int Node_0000000140DB1680::SetColor(float fHue, float fSaturation, float fValue)
{
    float f = 0.0f > fHue ? 0.0f : fHue;
    this->fHue = 360.0f < f ? 360.0f : f;
    f = 0.0f > fSaturation ? 0.0f : fSaturation;
    this->fSaturation = 360.0f < f ? 360.0f : f;
    f = 0.0f > fValue ? 0.0f : fValue;
    this->fValue = 1.0f < f ? 1.0f : f;
    for (int i = 0; i < nChildren; ++i)
        pChildren[i]->pVtbl->SetColor(pChildren[i], fHue, fSaturation, fValue);
    return 0;
}
