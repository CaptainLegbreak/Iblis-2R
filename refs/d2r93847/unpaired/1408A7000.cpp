int sub_00000001405F65F0(void* pObject);   // 0x00000001405F65F0

// 0x00000001408A7000
bool sub_00000001408A7000(void* pObject)
{
    int nValue = sub_00000001405F65F0(pObject);
    return nValue == 5 || nValue == 8 || nValue == 9 || nValue == 11;
}
