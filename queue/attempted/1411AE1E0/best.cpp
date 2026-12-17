struct Unknown_14074CA20 {void* p0;void* p8;};
int Size(Unknown_14074CA20**); // 0x0000000140A6CFB0
union Flags_1411AE1E0{unsigned int nValue;struct Bits{unsigned int bFirst:1,bSecond:1,bThird:1,nRest:29;} bits;};
struct Message_1411AE1E0{void* p0;Unknown_14074CA20* pUnknown;Flags_1411AE1E0 flags;unsigned int nCached;};
// 0x00000001411AE1E0
unsigned int sub_00000001411AE1E0(Message_1411AE1E0* pThis){unsigned int nSize=0;if((unsigned char)pThis->flags.nValue){nSize=2*pThis->flags.bits.bFirst;if(pThis->flags.bits.bSecond)nSize+=2;}if(pThis->pUnknown && pThis->pUnknown->p8)nSize+=Size(&pThis->pUnknown);pThis->nCached=nSize;unsigned int nPrefix;if(nSize<0x80)nPrefix=1;else if(nSize<0x4000)nPrefix=2;else if(nSize<0x200000)nPrefix=3;else if(nSize<0x10000000)nPrefix=4;else nPrefix=5;return nSize+nPrefix;}




