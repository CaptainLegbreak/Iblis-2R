struct IAllocator_415AEB00
{
 virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);
};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Node_1407BBE10 { Node_1407BBE10* pNext; unsigned int nKey; };
struct Map_1407BBE10 { unsigned long long nBuckets; Node_1407BBE10** ppBuckets; unsigned long long nCount; };
// 0x00000001407BBE10
unsigned long long sub_00000001407BBE10(Map_1407BBE10* pMap,const unsigned int& rKey)
{
 if(!pMap->ppBuckets)return 0;
 unsigned long long nMask=pMap->nBuckets-1;
 const unsigned int& nKey=rKey;
 Node_1407BBE10** ppLink=&pMap->ppBuckets[nMask&nKey];
 for(Node_1407BBE10* p=*ppLink;p && nKey!=p->nKey;p=p->pNext)ppLink=&p->pNext;
 Node_1407BBE10* pNode=*ppLink;
 if(!pNode)return 0;
 Node_1407BBE10* pNext=pNode->pNext;
 sub_0000000140BB4BD0()->Free(pNode);
 *ppLink=pNext;
 --pMap->nCount;
 return 1;
}



