// 0x0000000140CB49F0: when the key at 0x98 matches, copies this object's position and angle onto its target and
// notifies the target's owner.

struct Vector3_140CB49F0
{
    float fX;
    float fY;
    float fZ;
};

struct Target_140CB49F0
{
    char pad000[0xD40];
    Vector3_140CB49F0 tPosition;            // 0xD40
    float fAngle;                           // 0xD4C
    float fScale;                           // 0xD50
    char padD54[0xE50 - 0xD54];
    int nId;                                // 0xE50
};

struct Source_140CB49F0
{
    char pad00[0x88];
    float fAngle;                           // 0x88
    Vector3_140CB49F0 tPosition;            // 0x8C
    char aKey[0xC0 - 0x98];                 // 0x98
    Target_140CB49F0* pTarget;              // 0xC0
};

bool sub_0000000140CB4440(void* pObject, void* pKey);   // 0x0000000140CB4440
void sub_0000000140585910(int nId, Vector3_140CB49F0* pPosition, float fAngle, float fScale);   // 0x0000000140585910

// 0x0000000140CB49F0
void sub_0000000140CB49F0(Source_140CB49F0* pThis, void* pObject)
{
    if (sub_0000000140CB4440(pObject, pThis->aKey))
    {
        Target_140CB49F0* pTarget = pThis->pTarget;
        pTarget->tPosition = pThis->tPosition;
        pTarget->fAngle = pThis->fAngle;
        sub_0000000140585910(pTarget->nId, &pTarget->tPosition, pTarget->fAngle, pTarget->fScale);
    }
}
