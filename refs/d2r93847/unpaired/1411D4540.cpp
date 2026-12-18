// 0x41 when 0x1411D5230 returns non-zero, else 0.

int sub_00000001411D5230(void* pObject);   // 0x00000001411D5230

// 0x00000001411D4540
int sub_00000001411D4540(void* pObject)
{
    return sub_00000001411D5230(pObject) ? 0x41 : 0;
}
