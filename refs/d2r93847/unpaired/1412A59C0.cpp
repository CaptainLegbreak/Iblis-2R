// The pointer that the slot 0x1412A5A40 returns holds.

void** sub_00000001412A5A40(void* pObject);   // 0x00000001412A5A40

// 0x00000001412A59C0
void* sub_00000001412A59C0(void* pObject)
{
    return *sub_00000001412A5A40(pObject);
}
