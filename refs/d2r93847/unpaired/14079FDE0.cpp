int sub_00000001401936F0(void* pObject);   // 0x00000001401936F0
extern float g_0000000143437728;   // 0x0000000143437728

// 0x000000014079FDE0
float sub_000000014079FDE0(void* pObject)
{
    int nValue = sub_00000001401936F0(pObject);
    return -g_0000000143437728 * (float)nValue;
}
