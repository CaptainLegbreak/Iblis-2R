struct Entry_1400D4A90
{
    char aUnk00[0x4];
    int nId;            // 0x04
};

float sub_00000001400D4B00(void* pOwner, Entry_1400D4A90* pEntry, void* pTarget, int nId);   // 0x00000001400D4B00
float sub_00000001400D4470(void* pOwner, Entry_1400D4A90* pEntry, void* pTarget);   // 0x00000001400D4470

// Looks up the entry's value (falling back to the slower lookup when the first gives -1) and tests whether the limit exceeds it.
// 0x00000001400D4A90
bool sub_00000001400D4A90(void* pOwner, Entry_1400D4A90* pEntry, void* pTarget, float fLimit)
{
    int nId = -1;
    if (pEntry)
    {
        nId = pEntry->nId;
    }
    float fValue = sub_00000001400D4B00(pOwner, pEntry, pTarget, nId);
    if (fValue == -1.0f)
    {
        fValue = sub_00000001400D4470(pOwner, pEntry, pTarget);
    }
    return fLimit > fValue;
}
