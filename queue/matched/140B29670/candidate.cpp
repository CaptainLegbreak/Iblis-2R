unsigned int sub_0000000140B20340(void* pHandle);   // 0x0000000140B20340
struct Obj_140B29670 { char pad[0x138]; void* pHandle; };

// 0x0000000140B29670
unsigned long long sub_0000000140B29670(const Obj_140B29670* pThis)
{
    return sub_0000000140B20340(pThis->pHandle);
}
