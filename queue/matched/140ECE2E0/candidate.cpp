struct Mode_140ECE2E0
{
    float fScale;                                    // +0x00
    char _unk0x04[0x28 - 0x04];
};

extern int g_0000000141D1E8AC;                       // 0x0000000141D1E8AC
extern const Mode_140ECE2E0 g_00000001415E7A80[];    // 0x00000001415E7A80

struct Object_140ECE2E0
{
    char _unk0x000[0x1CC];
    bool bEnabled;                                   // +0x1CC
    char _unk0x1CD[0x1D0 - 0x1CD];
    float fScaledX;                                  // +0x1D0
    float fScaledY;                                  // +0x1D4
    float fX;                                        // +0x1D8
    float fY;                                        // +0x1DC
    char _unk0x1E0[0x1F0 - 0x1E0];
    char tChild[0x08];                               // +0x1F0
};

void sub_0000000140782400(void* pChild);   // 0x0000000140782400

// Rescales the stored position for the current mode, marks negative results as unset (-1), and updates the child.
// 0x0000000140ECE2E0
void sub_0000000140ECE2E0(Object_140ECE2E0* pObject)
{
    if (!pObject->bEnabled)
        return;

    const Mode_140ECE2E0& tMode = g_00000001415E7A80[g_0000000141D1E8AC];
    pObject->fScaledX = pObject->fX / tMode.fScale;
    pObject->fScaledY = pObject->fY / tMode.fScale;
    if (!(pObject->fScaledX >= 0.0f))
    {
        pObject->fScaledX = -1.0f;
        pObject->fX = -1.0f;
    }
    if (!(pObject->fScaledY >= 0.0f))
    {
        pObject->fScaledY = -1.0f;
        pObject->fY = -1.0f;
    }
    sub_0000000140782400(pObject->tChild);
}
