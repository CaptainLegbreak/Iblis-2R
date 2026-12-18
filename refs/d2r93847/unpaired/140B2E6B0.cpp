struct sub_0000000140B2EA50_Object;

unsigned char sub_0000000140A74350(void* pObject);   // 0x0000000140A74350
void sub_0000000140B2D870(sub_0000000140B2EA50_Object* pObject);   // 0x0000000140B2D870

// 0x0000000140B2E6B0
bool sub_0000000140B2E6B0(void* pObject)
{
    if (!sub_0000000140A74350(pObject))
    {
        return false;
    }

    sub_0000000140B2D870((sub_0000000140B2EA50_Object*)pObject);
    return true;
}
