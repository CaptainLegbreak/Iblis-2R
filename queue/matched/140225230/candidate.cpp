float PATH_WrapDirectionValue(float fValue, float fMin, float fMax);   // 0x0000000140223470

extern const int g_000000014163C190[64];   // 0x000000014163C190

struct Unit_140225230
{
    int nUnitType;                // 0x00
};

struct Mover_140225230
{
    char unk0x00[0x40];
    Unit_140225230* pUnit;        // 0x40
    unsigned char nFlags;         // 0x48 (0x40 = frozen)
    char unk0x49[0x07];
    int nMode;                    // 0x50
    char unk0x54[0x2C];
    float fCurrent;               // 0x80
    float fTarget;                // 0x84
    float fRate;                  // 0x88
};

// Sets a new target, wrapped into 0..64. Objects, items and unfrozen missiles snap to it; anything else picks a turn
// rate from the step table by how far the target is from the current value, and snaps when the table gives none.
// 0x0000000140225230
void sub_0000000140225230(Mover_140225230* pThis, float fValue)
{
    const float fTarget = PATH_WrapDirectionValue(fValue, 0.0f, 64.0f);
    Unit_140225230* pUnit = pThis->pUnit;
    bool bSnap = false;
    if (pUnit)
    {
        switch (pUnit->nUnitType)
        {
        case 2:
        case 4:
            bSnap = true;
            break;
        case 3:
            if (pThis->nFlags & 0x40)
                return;
            bSnap = true;
            break;
        }
    }
    if (bSnap)
    {
        pThis->fCurrent = fTarget;
        return;
    }
    const int nOld = (int)pThis->fCurrent;
    const int nNew = (int)fTarget;
    pThis->fTarget = fTarget;
    const char nDiff = nNew - nOld;
    int nRate = g_000000014163C190[nDiff & 0x3F];
    if (!nRate)
    {
        pThis->fCurrent = fTarget;
        return;
    }
    if (pThis->nMode == 0x11)
        nRate = 8 * (nRate < 0 ? -1 : nRate > 0);
    pThis->fRate = (float)nRate;
}
