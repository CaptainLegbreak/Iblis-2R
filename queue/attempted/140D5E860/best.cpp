struct Vec3_0000000140D5E3A0
{
    float fX;                               // 0x00
    float fY;                               // 0x04
    float fZ;                               // 0x08

    Vec3_0000000140D5E3A0(float x, float y, float z) : fX(x), fY(y), fZ(z) {}
};

int sub_0000000140D7F250(void* pScene, void* pUnused, void* pArg3, int nFlags, Vec3_0000000140D5E3A0* pFrom, Vec3_0000000140D5E3A0* pTo);   // 0x0000000140D7F250
// iblis: differs this caller passes two positions in the fifth and sixth arguments and nothing in the third

struct Object_0000000140D5E3A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual bool IsActive();
    void* unk0x08;
    void* unk0x10;
    void* pScene;                           // 0x18
};

// Asks the scene to accept (x, y, z) when the object is active; true when the scene returns 0.
// 0x0000000140D5E860
bool sub_0000000140D5E860(Object_0000000140D5E3A0* pThis, float fFromX, float fFromY, float fFromZ, float fToX, float fToY, float fToZ)
{
    if (!pThis->IsActive())
        return false;
    Vec3_0000000140D5E3A0 tFrom(fFromX, fFromY, fFromZ);
    Vec3_0000000140D5E3A0 tTo(fToX, fToY, fToZ);
    return sub_0000000140D7F250(pThis->pScene, nullptr, nullptr, 0, &tFrom, &tTo) == 0;
}
