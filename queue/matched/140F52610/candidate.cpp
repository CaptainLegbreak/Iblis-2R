struct Mode_140F52610
{
    float fScale;                                    // +0x00
    char _unk0x04[0x28 - 0x04];
};

extern int g_0000000141E0DAD4;                       // 0x0000000141E0DAD4
extern const Mode_140F52610 g_00000001416CF880[];    // 0x00000001416CF880

struct Object_140F52610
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

void sub_00000001407F3520(void* pChild);   // 0x00000001407F3520

// Rescales the stored position for the current mode, marks negative results as unset (-1), and updates the child.
// 0x0000000140F52610
void sub_0000000140F52610(Object_140F52610* pObject)
{
    if (!pObject->bEnabled)
        return;

    const Mode_140F52610& tMode = g_00000001416CF880[g_0000000141E0DAD4];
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
    sub_00000001407F3520(pObject->tChild);
}
