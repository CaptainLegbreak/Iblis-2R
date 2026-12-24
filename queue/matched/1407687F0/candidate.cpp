struct Reader_1407687F0 { virtual int Read(long long nOffset,long long nCount,void* pOut); };
// 0x00000001407687F0
long long sub_00000001407687F0(Reader_1407687F0* pReader,long long nOffset,long long nBytes)
{
 if(!pReader || nOffset<0 || (unsigned long long)(nBytes-1)>7)return -2;
 unsigned long long nValue=0;
 for(long long i=0;i<nBytes;++i)
 {
  unsigned char nByte;
  int nResult=pReader->Read(nOffset,1,&nByte);
  if(nResult<0)return nResult;
  ++nOffset;
  nValue=(nValue<<8)|nByte;
 }
 return nValue;
}
