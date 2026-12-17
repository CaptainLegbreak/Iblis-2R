inline unsigned int ReadBE32_1409EB530(const unsigned char*& p){unsigned int n= (((((unsigned int)p[0]<<8)|p[1])<<8|p[2])<<8)|p[3];p+=4;return n;}
inline unsigned int ReadBE24_1409EB530(const unsigned char* p){return (((unsigned int)p[0]<<8)|p[1])<<8|p[2];}
// 0x00000001409EB530
int sub_00000001409EB530(const unsigned char* pData,unsigned int nValue)
{
 unsigned int nLow=0,nHigh=ReadBE32_1409EB530(pData);
 const unsigned char* pEntries=pData+3;
 while(nLow<nHigh){unsigned int nMid=(nHigh+nLow)>>1;const unsigned char* p=pEntries+4*nMid;unsigned int nBase=ReadBE24_1409EB530(p-3);if(nValue<nBase)nHigh=nMid;else if(nValue<=nBase+*p)return 1;else nLow=nMid+1;}
 return 0;
}
