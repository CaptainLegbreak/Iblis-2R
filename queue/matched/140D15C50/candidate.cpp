struct Vector_140D15C50
{
    float x;
    float y;
    float z;
};

struct Channel_140D15C50
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27();
    virtual void Slot28(); virtual void Slot29(); virtual void Slot30();
    virtual int Update3D();                     // 0xF8

    char pad08[0x48 - 0x08];
    unsigned int nFlags;                        // 0x48
};

struct Sound3D_140D15C50
{
    char pad000[0x88];
    int nChannels;                              // 0x88
    Channel_140D15C50* apChannels[1];           // 0x90
    char pad098[0x114 - 0x98];
    unsigned int nFlags;                        // 0x114
    char pad118[0x214 - 0x118];
    Vector_140D15C50 tPosition;                 // 0x214
    Vector_140D15C50 tVelocity;                 // 0x220

    int Set3DAttributes(const Vector_140D15C50* pPosition, const Vector_140D15C50* pVelocity);
};

// Stores a new 3D position and velocity, marking the object dirty when either changed, then has every channel
// update; returns the first channel error.
// 0x0000000140D15C50
int Sound3D_140D15C50::Set3DAttributes(const Vector_140D15C50* pPosition, const Vector_140D15C50* pVelocity)
{
    int nResult = 0;
    if (!apChannels[0])
        return 0x24;
    if (!(apChannels[0]->nFlags & 0x10))
        return 0x2F;
    if (pPosition)
    {
        if (tPosition.x != pPosition->x || tPosition.y != pPosition->y || tPosition.z != pPosition->z)
            nFlags |= 0x10;
        tPosition = *pPosition;
    }
    if (pVelocity)
    {
        if (tVelocity.x != pVelocity->x || tVelocity.y != pVelocity->y || tVelocity.z != pVelocity->z)
            nFlags |= 0x10;
        tVelocity = *pVelocity;
    }
    if (!(apChannels[0]->nFlags & 0x10))
        return 0;
    for (int i = 0; i < nChannels; ++i)
    {
        int nChannelResult = apChannels[i]->Update3D();
        if (!nResult)
            nResult = nChannelResult;
    }
    return nResult;
}
