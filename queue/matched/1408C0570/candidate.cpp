struct Object_1408C1330;
void sub_00000001408C1330(void* pContext, Object_1408C1330* pObject);   // 0x00000001408C1330

// 0x00000001408C0570
void sub_00000001408C0570(void** ppData)
{
    if (*ppData)
    {
        sub_00000001408C1330((void*)ppData, (Object_1408C1330*)(*ppData));
    }
}
