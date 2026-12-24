struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60

struct String_1409BA100{void* pData;unsigned long long nSize;long long nCapacity;char inlineBuffer[16];~String_1409BA100(){if(nCapacity>=0){void* p=pData;sub_0000000140B3AC60()->Free(p);pData=nullptr;}}};
struct Node_1409BA100{void* pParent;Node_1409BA100* pRight;Node_1409BA100* pLeft;char unknown18[0xA0-0x18];String_1409BA100 text;};
// 0x00000001409BA100
void sub_00000001409BA100(void* pTree,Node_1409BA100* pNode){while(pNode){sub_00000001409BA100(pTree,pNode->pRight);Node_1409BA100* pNext=pNode->pLeft;pNode->~Node_1409BA100();sub_0000000140B3AC60()->Free(pNode);pNode=pNext;}}
