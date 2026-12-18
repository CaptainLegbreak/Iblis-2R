unsigned char sub_0000000140A74350(void* pObject);   // 0x0000000140A74350
void sub_0000000140B19D90(void* pObject);   // 0x0000000140B19D90

// 0x0000000140B182F0
bool sub_0000000140B182F0(void* pObject)
{
    if (!sub_0000000140A74350(pObject))
    {
        return false;
    }

    sub_0000000140B19D90(pObject);
    return true;
}
