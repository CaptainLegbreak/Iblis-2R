// Passes what 0x14139FA10 returns for the object to 0x1410A2B80 (tail call).

void* sub_000000014139FA10(void* pObject);   // 0x000000014139FA10
void sub_00000001410A2B80(void* pValue);   // 0x00000001410A2B80

// 0x000000014139FAA0
void sub_000000014139FAA0(void* pObject)
{
    sub_00000001410A2B80(sub_000000014139FA10(pObject));
}
