int sub_0000000140B6D620(void** pFile, const char* szName, const void* pData, unsigned int nSize);   // 0x0000000140B6D620
// non-original: inferred chunked writer interface from diagnostic and byte count.
// 0x140B6D970
int sub_0000000140B6D970(void*writer,unsigned long long size){char zeros[4096]={};while(size){auto count=size>sizeof zeros?sizeof zeros:size;int result=sub_0000000140B6D620((void**)writer, "zero fill", zeros, (unsigned)count);if(result)return result;size-=count;}return 0;}

