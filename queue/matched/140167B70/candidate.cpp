void sub_0000000140663DD0(char* pThis, void* p2, void* p3, void* p4);   // 0x0000000140663DD0
void sub_0000000140BC8180(void* pList, char* pObject);   // 0x0000000140BC8180
struct Pool_15B2CC0;
extern Pool_15B2CC0 g_0000000141E14800;   // 0x0000000141E14800

// 0x0000000140167B70
void sub_0000000140167B70(char* pObject, void* p2, void* p3, void* p4)
{
    sub_0000000140663DD0(pObject, p2, p3, p4);
    sub_0000000140BC8180(&g_0000000141E14800, pObject);
}
