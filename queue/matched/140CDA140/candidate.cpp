struct Vec3_0000000140CDA140
{
    float fX;                               // 0x00
    float fY;                               // 0x04
    float fZ;                               // 0x08

    Vec3_0000000140CDA140(float x, float y, float z) : fX(x), fY(y), fZ(z) {}
};

int sub_0000000140CFAF80(void* pScene, void* pUnused, Vec3_0000000140CDA140* pPosition, int nFlags, void* pOut1, void* pOut2);   // 0x0000000140CFAF80

struct Object_0000000140CDA140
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

// Asks the scene to place the object at (x, y, z) when the object is active; true when the scene returns 0.
// 0x0000000140CDA140
bool sub_0000000140CDA140(Object_0000000140CDA140* pThis, float fX, float fY, float fZ)
{
    if (!pThis->IsActive())
        return false;
    Vec3_0000000140CDA140 tPosition(fX, fY, fZ);
    return sub_0000000140CFAF80(pThis->pScene, nullptr, &tPosition, 0, nullptr, nullptr) == 0;
}
