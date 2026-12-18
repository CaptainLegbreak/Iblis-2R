unsigned char sub_0000000140A4B470(void* pObject);   // 0x0000000140A4B470
void sub_0000000140AB9BA0(void* pObject);   // 0x0000000140AB9BA0

// 0x0000000140AB5FF0
bool sub_0000000140AB5FF0(void* pObject)
{
    if (!sub_0000000140A4B470(pObject))
    {
        return false;
    }

    sub_0000000140AB9BA0(pObject);
    return true;
}
