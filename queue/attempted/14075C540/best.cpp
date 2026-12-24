struct Reader_14075C540 {const unsigned char* pData;unsigned long long nLengthBits,nBytePos,nBitPos;int nError;};
// non-original: typed view names the two constant mask tables through the PE image base, matching observed image-relative addressing.
struct MaskImage_14075C540 {char padding[0x165AC30];unsigned char byteMasks[8];unsigned int bitMasks[9];};
extern const MaskImage_14075C540 __ImageBase; // 0x0000000140000000
// Reads a bounded bit range, clamping to remaining input and setting the range-error flag.
// 0x000000014075C540
unsigned int sub_000000014075C540(Reader_14075C540* p,unsigned long long nBits) {
 unsigned long long bit=p->nBitPos,total=p->nBytePos*8+bit+nBits;
 if(total>p->nLengthBits) {nBits+=p->nLengthBits-total;p->nError=1;}
 unsigned int result=0;unsigned long long shift=0;
 if(nBits) {
  const unsigned char* data=p->pData;
  do {
   unsigned int value=*(const unsigned char*)((unsigned long long)&__ImageBase+0x165AC30+bit);
   unsigned char oldBit=(unsigned char)bit;unsigned long long available=8-bit,take=nBits;
   switch(available<=nBits) {case 0:take=nBits;break;default:take=available;break;}
   value&=*data;bit+=take;value>>=oldBit;nBits-=take;p->nBitPos=bit;
   value&=__ImageBase.bitMasks[take];unsigned long long oldShift=shift;shift+=take;value<<=oldShift;result+=value;
   if(bit==8) {++data;p->nBitPos=0;++p->nBytePos;bit=0;p->pData=data;}
  }while(nBits);
 }
 return result;
}
