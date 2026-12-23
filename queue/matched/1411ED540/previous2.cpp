struct Unknown_14074CA20 {void* p0;void* p8;};
int Size(Unknown_14074CA20**); // 0x0000000140A6CFB0
union Flags_1411AE1E0{unsigned int nValue;struct Bits{unsigned int bFirst:1,bSecond:1,bThird:1,nRest:29;} bits;};
struct Message_1411ED240{void* p0;Unknown_14074CA20* pUnknown;Flags_1411AE1E0 flags;unsigned int nCached;void* pFirst;void* pSecond;};
extern Message_1411ED240* const DeclineInvitationRequest_default_instance_; // 0x0000000141E0FDA8
int MessageSize_14118E1C0(void*); // 0x000000014118E1C0
int sub_00000001411ADC60(void*); // 0x00000001411ADC60
// 0x00000001411ED540
unsigned int sub_00000001411ED540(Message_1411ED240* pThis){unsigned int nSize=0;unsigned int nBits=pThis->flags.nValue;if((unsigned char)nBits){Message_1411ED240* pDefault=DeclineInvitationRequest_default_instance_;if(nBits&1){nSize=1+MessageSize_14118E1C0(pThis->pFirst?pThis->pFirst:pDefault->pFirst);nBits=pThis->flags.nValue;}if(((unsigned char)(nBits>>1))&1){unsigned int nChild=sub_00000001411ADC60(pThis->pSecond?pThis->pSecond:pDefault->pSecond);++nSize;nSize+=nChild;nBits=pThis->flags.nValue;}if(((unsigned char)(nBits>>2))&1)nSize+=9;}if(pThis->pUnknown && pThis->pUnknown->p8)nSize+=Size(&pThis->pUnknown);pThis->nCached=nSize;return nSize;}



