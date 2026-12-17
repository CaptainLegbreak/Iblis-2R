struct Stream_1409D9670;
typedef unsigned int (*ReadFn1409D9670)(Stream_1409D9670*,unsigned int,void*,unsigned int);
struct Memory_1409D96F0 { void* reserved; void* (*Allocate)(Memory_1409D96F0*,int); void (*Free)(Memory_1409D96F0*,void*); };
struct Stream_1409D9670 { unsigned char* pData;unsigned int nLength,nPos;char unknown10[16];ReadFn1409D9670 pfnRead;void* unknown28;Memory_1409D96F0* pMemory;unsigned char* pStart;unsigned char* pEnd; };
// Obtains a contiguous read window, allocating and reading through the callback when necessary.
// 0x00000001409D96F0
int sub_00000001409D96F0(Stream_1409D9670* p,unsigned int nSize) {
 unsigned int nLength=p->nLength;unsigned char* start=nullptr;int error=0;
 if(p->pfnRead) {
  Memory_1409D96F0* m=p->pMemory;
  if(nSize>nLength)return 0x55;
  unsigned char* data=nullptr;
  if((int)nSize>0) {data=(unsigned char*)m->Allocate(m,nSize);if(!data)error=0x40;}
  else if((int)nSize<0) {p->pData=nullptr;return 6;}
  p->pData=data;if(error)return error;
  unsigned int read=p->pfnRead(p,p->nPos,data,nSize);data=p->pData;
  if(read<nSize) {if(data)m->Free(m,data);p->pData=nullptr;error=0x55;}else start=data;
  p->nPos+=read;
 } else {
  unsigned int pos=p->nPos;
  if(pos>=nLength || nLength-pos<nSize)return 0x55;
  start=p->pData+pos;p->nPos=pos+nSize;
 }
 p->pStart=start;p->pEnd=start+nSize;return error;
}
