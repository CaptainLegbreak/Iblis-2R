// 0x0000000140D37E00: when the key at 0x98 matches, copies this object's position and angle onto its target and
// notifies the target's owner.

struct Vector3_140D37E00
{
    float fX;
    float fY;
    float fZ;
};

struct Target_140D37E00
{
    char pad000[0xD40];
    Vector3_140D37E00 tPosition;            // 0xD40
    float fAngle;                           // 0xD4C
    float fScale;                           // 0xD50
    char padD54[0xE50 - 0xD54];
    int nId;                                // 0xE50
};

struct Source_140D37E00
{
    char pad00[0x88];
    float fAngle;                           // 0x88
    Vector3_140D37E00 tPosition;            // 0x8C
    char aKey[0xC0 - 0x98];                 // 0x98
    Target_140D37E00* pTarget;              // 0xC0
};

bool sub_0000000140D37850(void* pObject, void* pKey);   // 0x0000000140D37850
void sub_00000001405F4730(int nId, Vector3_140D37E00* pPosition, float fAngle, float fScale);   // 0x00000001405F4730

// 0x0000000140D37E00
void sub_0000000140D37E00(Source_140D37E00* pThis, void* pObject)
{
    if (sub_0000000140D37850(pObject, pThis->aKey))
    {
        Target_140D37E00* pTarget = pThis->pTarget;
        pTarget->tPosition = pThis->tPosition;
        pTarget->fAngle = pThis->fAngle;
        sub_00000001405F4730(pTarget->nId, &pTarget->tPosition, pTarget->fAngle, pTarget->fScale);
    }
}
