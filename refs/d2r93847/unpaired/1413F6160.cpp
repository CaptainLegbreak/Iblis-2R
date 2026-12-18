// Passes what 0x1413F4D10 returns for the object to 0x141784D70 (tail call).

void* sub_00000001413F4D10(void* pObject);   // 0x00000001413F4D10
void sub_0000000141784D70(void* pValue);   // 0x0000000141784D70

// 0x00000001413F6160
void sub_00000001413F6160(void* pObject)
{
    sub_0000000141784D70(sub_00000001413F4D10(pObject));
}
