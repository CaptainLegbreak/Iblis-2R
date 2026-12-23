struct Object_140932BA0;
void sub_0000000140932BA0(void* pContext, Object_140932BA0* pObject);   // 0x0000000140932BA0

// 0x0000000140931DE0
void sub_0000000140931DE0(void** ppData)
{
    if (*ppData)
    {
        sub_0000000140932BA0((void*)ppData, (Object_140932BA0*)(*ppData));
    }
}
