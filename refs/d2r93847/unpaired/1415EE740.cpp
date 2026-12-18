// 0x39 when 0x1415FD0B0 returns non-zero, else 0.

int sub_00000001415FD0B0(void* pObject);   // 0x00000001415FD0B0

// 0x00000001415EE740
int sub_00000001415EE740(void* pObject)
{
    return sub_00000001415FD0B0(pObject) ? 0x39 : 0;
}
