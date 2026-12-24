unsigned int sub_0000000140AA6470(void* pHandle);   // 0x0000000140AA6470
struct Obj_140AAF670 { char pad[0x138]; void* pHandle; };

// 0x0000000140AAF670
unsigned long long sub_0000000140AAF670(const Obj_140AAF670* pThis)
{
    return sub_0000000140AA6470(pThis->pHandle);
}
