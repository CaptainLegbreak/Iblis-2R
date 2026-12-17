struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct String_14113ACC0{void* pData;unsigned long long nLength;long long nCapacity;char a[16];~String_14113ACC0(){if(nCapacity>=0){void* p=pData;sub_0000000140BB4BD0()->Free(p);}}};
struct Node_14113ACC0{void* pParent;Node_14113ACC0* pRight;Node_14113ACC0* pLeft;char unk18[8];String_14113ACC0 first,second;};
// 0x000000014113ACC0
void sub_000000014113ACC0(void* pTree,Node_14113ACC0* pNode){while(pNode){sub_000000014113ACC0(pTree,pNode->pRight);Node_14113ACC0* pNext=pNode->pLeft;pNode->~Node_14113ACC0();sub_0000000140BB4BD0()->Free(pNode);pNode=pNext;}}
