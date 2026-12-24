void sub_00000001405F4490(char* pThis, void* p2, void* p3, void* p4);   // 0x00000001405F4490
void sub_0000000140B4DDE0(void* pList, char* pObject);   // 0x0000000140B4DDE0
struct Pool_15B2CC0;
extern Pool_15B2CC0 g_0000000141D25580;   // 0x0000000141D25580

// 0x0000000140139690
void sub_0000000140139690(char* pObject, void* p2, void* p3, void* p4)
{
    sub_00000001405F4490(pObject, p2, p3, p4);
    sub_0000000140B4DDE0(&g_0000000141D25580, pObject);
}
