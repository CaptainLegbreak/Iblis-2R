struct Stream_1407D9720 {virtual int Read(long long nOffset,unsigned int nSize,void* pBuffer)=0;};
// Reads a one-to-four-byte leading-marker integer, retaining its marker bits; -2 invalid, -3 pending.
// 0x00000001407D9720
long long sub_00000001407D9720(Stream_1407D9720* p,long long offset,int* pLength) {
 if(!p || offset<0)return -2;
 unsigned char byte=0;int error=p->Read(offset,1,&byte);
 if(error<0)return -2;if(error>0)return -3;if(!byte)return -2;
 int length=0;
 for(int index=0;index<4;++index)if(byte&(0x80>>index)){length=index+1;break;}
 if(!length)return -2;
 unsigned long long result=byte;
 unsigned int i=1;
 if((int)i<length)do {error=p->Read(offset+(unsigned int)i,1,&byte);if(error<0)return -2;if(error>0)return -3;++i;result=(result<<8)|byte;}while((int)i<length);
 *pLength=length;return (long long)result;
}
