struct Node_1410B6680;
void sub_00000001410B6680(void* pTree,Node_1410B6680* pNode);   // 0x00000001410B6680

// 0x00000001412B9210
void sub_00000001412B9210(char* p1)
{
    sub_00000001410B6680(p1 + 0x10, (Node_1410B6680*)(*(void**)(p1 + 0x10)));
}
