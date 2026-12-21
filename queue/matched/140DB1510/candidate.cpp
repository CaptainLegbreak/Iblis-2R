class Node_140DB1510
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual int SetScale(float fX, float fY, float fZ);

    char unk0x08[0x78 - 0x08];
    float fScaleX;                          // 0x78
    float fScaleY;                          // 0x7C
    float fScaleZ;                          // 0x80
    char unk0x84[0xE8 - 0x84];
    int nChildren;                          // 0xE8
    char unk0xEC[0x04];
    Node_140DB1510* apChildren[1];          // 0xF0
};

// Sets each non-negative scale component, then passes the scale on to every child.
// 0x0000000140DB1510
int Node_140DB1510::SetScale(float fX, float fY, float fZ)
{
    if (fX >= 0.0f)
        fScaleX = fX;
    if (fY >= 0.0f)
        fScaleY = fY;
    if (fZ >= 0.0f)
        fScaleZ = fZ;
    for (int i = 0; i < nChildren; ++i)
        apChildren[i]->SetScale(fX, fY, fZ);
    return 0;
}
