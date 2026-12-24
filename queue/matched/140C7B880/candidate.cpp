// Refreshes the cached level from the global source and its percentage, then recomputes the rest.
struct Setting_0000000140093760;
Setting_0000000140093760* sub_0000000140095FF0();   // 0x0000000140095FF0
int sub_00000001407B2D20(void* pObject);   // 0x00000001407B2D20

struct sub_0000000140C7B880_Owner
{
    char unk0x000[0x1E0];
    float fPercent;   // +0x1E8
    char unk0x1EC[0x0C];
    int nLevel;       // +0x1F8
};

void sub_0000000140C7C160(sub_0000000140C7B880_Owner* pThis);   // 0x0000000140C7C160

// 0x0000000140C7B880
void sub_0000000140C7B880(sub_0000000140C7B880_Owner* pThis)
{
    int nLevel = sub_00000001407B2D20(((void*)sub_0000000140095FF0()));
    pThis->nLevel = nLevel;
    pThis->fPercent = (float)nLevel / 100.0f;
    sub_0000000140C7C160(pThis);
}
