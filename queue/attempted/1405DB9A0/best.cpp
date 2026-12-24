
#include <string.h>
struct Record_1405DB9A0{void* p0;const char* pData;unsigned int nSize;};
struct Element_1415279A0{Record_1405DB9A0* pRecord;void* p8;unsigned int nOffset,n14;};
extern Element_1415279A0* g_0000000141996CF0; // 0x0000000141996CF0
extern unsigned long long g_0000000141996CF8; // 0x0000000141996CF8
struct Handle_1405DB9A0{Record_1405DB9A0* pRecord;};
// 0x00000001405DB9A0
bool sub_00000001405DB9A0(Handle_1405DB9A0* pHandle,void* pBuffer,unsigned int nBytes,unsigned int* pRead){if(pRead)*pRead=0;auto count=g_0000000141996CF8;auto first=g_0000000141996CF0;auto end=first+count;auto key=pHandle->pRecord;auto p=first;for(;p!=end;++p)if(p->pRecord==key)break;if(p==end)return false;auto record=p->pRecord;unsigned int n=record->nSize-p->nOffset;if(nBytes<n)n=nBytes;memcpy(pBuffer,record->pData+p->nOffset,n);p->nOffset+=n;if(pRead)*pRead=n;return true;}
