
struct Prefix_140DD1F40{virtual void Slot0();char unknown8[0x30];};
struct Interface_140DD1F40{virtual void Slot1();};
struct Buffer_140DD1F40:Prefix_140DD1F40,Interface_140DD1F40{char unknown40[0x330-0x40];unsigned int nCapacity;char unknown334[4];char* pData;};
// 0x0000000140DD1F40
int sub_0000000140DD1F40(Interface_140DD1F40* p,unsigned int nOffset,unsigned int nSize,void** pFirst,void** pSecond,unsigned int* pFirstSize,unsigned int* pSecondSize){auto buffer=static_cast<Buffer_140DD1F40*>(p);const unsigned int capacity=buffer->nCapacity;unsigned int offset=nOffset%capacity;unsigned int savedSize=nSize;unsigned int total=nSize+offset;*pFirst=buffer->pData+offset;if(total>capacity){*pSecond=buffer->pData;*pFirstSize=buffer->nCapacity-offset;*pSecondSize=savedSize-(buffer->nCapacity-offset);}else{*pSecond=nullptr;*pFirstSize=savedSize;*pSecondSize=0;}return 0;}
