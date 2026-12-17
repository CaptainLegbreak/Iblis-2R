struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0

struct String_140A2CD10{void* pData;unsigned long long nSize;long long nCapacity;char inlineBuffer[16];~String_140A2CD10(){if(nCapacity>=0){void* p=pData;sub_0000000140BB4BD0()->Free(p);pData=nullptr;}}};
struct Node_140A2CD10{void* pParent;Node_140A2CD10* pRight;Node_140A2CD10* pLeft;char unknown18[0xA0-0x18];String_140A2CD10 text;};
// 0x0000000140A2CD10
void sub_0000000140A2CD10(void* pTree,Node_140A2CD10* pNode){while(pNode){sub_0000000140A2CD10(pTree,pNode->pRight);Node_140A2CD10* pNext=pNode->pLeft;pNode->~Node_140A2CD10();sub_0000000140BB4BD0()->Free(pNode);pNode=pNext;}}
