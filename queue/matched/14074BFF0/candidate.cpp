struct IAllocator_415AEB00
{
 virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);
};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Node_14074BFF0 { Node_14074BFF0* pNext; unsigned int nKey; };
struct Map_14074BFF0 { unsigned long long nBuckets; Node_14074BFF0** ppBuckets; unsigned long long nCount; };
// 0x000000014074BFF0
unsigned long long sub_000000014074BFF0(Map_14074BFF0* pMap,const unsigned int& rKey)
{
 if(!pMap->ppBuckets)return 0;
 unsigned long long nMask=pMap->nBuckets-1;
 const unsigned int& nKey=rKey;
 Node_14074BFF0** ppLink=&pMap->ppBuckets[nMask&nKey];
 for(Node_14074BFF0* p=*ppLink;p && nKey!=p->nKey;p=p->pNext)ppLink=&p->pNext;
 Node_14074BFF0* pNode=*ppLink;
 if(!pNode)return 0;
 Node_14074BFF0* pNext=pNode->pNext;
 sub_0000000140B3AC60()->Free(pNode);
 *ppLink=pNext;
 --pMap->nCount;
 return 1;
}



