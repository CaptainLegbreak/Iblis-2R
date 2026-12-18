unsigned char sub_0000000140A74350(void* pObject);   // 0x0000000140A74350
void sub_0000000140B18610(void* pObject);   // 0x0000000140B18610

// 0x0000000140B18290
bool sub_0000000140B18290(void* pObject)
{
    if (!sub_0000000140A74350(pObject))
    {
        return false;
    }

    sub_0000000140B18610(pObject);
    return true;
}
