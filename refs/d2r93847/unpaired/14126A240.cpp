// Passes what 0x1412840F0 returns for the object to 0x141284230 (tail call).

void* sub_00000001412840F0(void* pObject);   // 0x00000001412840F0
void sub_0000000141284230(void* pValue);   // 0x0000000141284230

// 0x000000014126A240
void sub_000000014126A240(void* pObject)
{
    sub_0000000141284230(sub_00000001412840F0(pObject));
}
