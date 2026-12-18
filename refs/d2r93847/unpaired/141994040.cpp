// True when 0x1419A1280's count of 24-byte entries comes to exactly one entry's size.

unsigned char sub_00000001419A1280(void* pObject);   // 0x00000001419A1280

// 0x0000000141994040
bool sub_0000000141994040(void* pObject)
{
    return sub_00000001419A1280(pObject) * 24 == 24;
}
