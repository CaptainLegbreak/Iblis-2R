
#include <string.h>
struct Record_14064B150{void* p0;const char* pData;unsigned int nSize;};
struct Element_1415B6120{Record_14064B150* pRecord;void* p8;unsigned int nOffset,n14;};
extern Element_1415B6120* g_0000000141A85EF0; // 0x0000000141A85EF0
extern unsigned long long g_0000000141A85EF8; // 0x0000000141A85EF8
struct Handle_14064B150{Record_14064B150* pRecord;};
// 0x000000014064B150
bool sub_000000014064B150(Handle_14064B150* pHandle,void* pBuffer,unsigned int nBytes,unsigned int* pRead){if(pRead)*pRead=0;auto count=g_0000000141A85EF8;auto first=g_0000000141A85EF0;auto end=first+count;auto key=pHandle->pRecord;auto p=first;for(;p!=end;++p)if(p->pRecord==key)break;if(p==end)return false;auto record=p->pRecord;unsigned int n=record->nSize-p->nOffset;if(nBytes<n)n=nBytes;memcpy(pBuffer,record->pData+p->nOffset,n);p->nOffset+=n;if(pRead)*pRead=n;return true;}
