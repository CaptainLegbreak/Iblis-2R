void sub_0000000140A3BEB0(void* pObject, int nValue, unsigned int nFlags);   // 0x0000000140A3BEB0

// 0x0000000140AB2890
void sub_0000000140AB2890(void** ppObject)
{
    if (*ppObject)
    {
        sub_0000000140A3BEB0(*ppObject, 0, 0);
        *ppObject = nullptr;
    }
}
