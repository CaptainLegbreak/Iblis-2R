struct Input_1407C75D0{const void* pData;unsigned int nSize;};
struct Arg_1407C75D0{union{unsigned long long nValue;unsigned int nSize;};union{const void* pData;unsigned long long nPacked;struct{unsigned int nAux;unsigned short nReserved,nFlags;};};};
// The fourth opaque argument remains live and is forwarded unchanged in R9.
void sub_000000014006A040(void*,Arg_1407C75D0*,Arg_1407C75D0*,void*); // 0x000000014006A040
// 0x00000001407C75D0
void sub_00000001407C75D0(void* pContext,Input_1407C75D0* pInput,long long nValue,void* pForwarded)
{
 Arg_1407C75D0 tInteger;tInteger.nValue=nValue;tInteger.nPacked=0;
 Arg_1407C75D0 tString={};tString.nFlags=0x405;
 tString.nPacked=(tString.nPacked&0xFFFF000000000000ull)|(unsigned long long)pInput->pData;
 tString.nSize=pInput->nSize;
 tInteger.nFlags=0x116;if(nValue>=0)tInteger.nFlags=0x196;
 if(!(0xFFFFFFFF00000000ull & nValue))tInteger.nFlags|=0x40;
 if(!(0xFFFFFFFF80000000ull & nValue))tInteger.nFlags|=0x20;
 sub_000000014006A040(pContext,&tString,&tInteger,pForwarded);
}




