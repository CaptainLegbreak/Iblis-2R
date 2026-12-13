struct Vec3_0000000140D5E3A0
{
    float fX;                               // 0x00
    float fY;                               // 0x04
    float fZ;                               // 0x08

    Vec3_0000000140D5E3A0(float x, float y, float z) : fX(x), fY(y), fZ(z) {}
};

int sub_0000000140D7F250(void* pScene, void* pUnused, void* pArg3, Vec3_0000000140D5E3A0* pPosition, void* pOut1, void* pOut2);   // 0x0000000140D7F250
// iblis: differs this caller passes the position in the fourth slot (r9), so that slot is a pointer here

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

// Asks the scene to check (x, y, z) in its fourth slot when the object is active; true when the scene returns 0.
// 0x0000000140D5E4D0
bool sub_0000000140D5E4D0(Object_0000000140D5E3A0* pThis, float fX, float fY, float fZ)
{
    if (pThis->IsActive())
    {
        Vec3_0000000140D5E3A0 tPosition(fX, fY, fZ);
        if (sub_0000000140D7F250(pThis->pScene, nullptr, nullptr, &tPosition, nullptr, nullptr) == 0)
            return true;
    }
    return false;
}
