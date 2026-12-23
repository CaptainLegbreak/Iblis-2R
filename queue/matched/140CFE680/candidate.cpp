// Refreshes the cached level from the global source and its percentage, then recomputes the rest.
struct Setting_00000001400A4060;
Setting_00000001400A4060* sub_00000001400A68F0();   // 0x00000001400A68F0
int sub_0000000140823E40(void* pObject);   // 0x0000000140823E40

struct sub_0000000140CFE680_Owner
{
    char unk0x000[0x1E8];
    float fPercent;   // +0x1E8
    char unk0x1EC[0x0C];
    int nLevel;       // +0x1F8
};

void sub_0000000140CFEF60(sub_0000000140CFE680_Owner* pThis);   // 0x0000000140CFEF60

// 0x0000000140CFE680
void sub_0000000140CFE680(sub_0000000140CFE680_Owner* pThis)
{
    int nLevel = sub_0000000140823E40(((void*)sub_00000001400A68F0()));
    pThis->nLevel = nLevel;
    pThis->fPercent = (float)nLevel / 100.0f;
    sub_0000000140CFEF60(pThis);
}
