struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct String_1410B6680{void* pData;unsigned long long nLength;long long nCapacity;char a[16];~String_1410B6680(){if(nCapacity>=0){void* p=pData;sub_0000000140B3AC60()->Free(p);}}};
struct Node_1410B6680{void* pParent;Node_1410B6680* pRight;Node_1410B6680* pLeft;char unk18[8];String_1410B6680 first,second;};
// 0x00000001410B6680
void sub_00000001410B6680(void* pTree,Node_1410B6680* pNode){while(pNode){sub_00000001410B6680(pTree,pNode->pRight);Node_1410B6680* pNext=pNode->pLeft;pNode->~Node_1410B6680();sub_0000000140B3AC60()->Free(pNode);pNode=pNext;}}
