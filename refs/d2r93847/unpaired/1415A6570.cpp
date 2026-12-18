void sub_00000001415AE230(void* pObject, int nArg1, int nArg2, int nArg3);   // 0x00000001415AE230

// 0x00000001415A6570
int sub_00000001415A6570(void* pContext, void* pObject)
{
    sub_00000001415AE230(pObject, 0, 0x2000, 0x1F0);
    return 0;
}
