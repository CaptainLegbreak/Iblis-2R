struct Input_1407C75D0{const void* pData;unsigned int nSize;};
struct Arena_14006B2D0;
struct Value_14006A040{
    Value_14006A040& AddMember(Value_14006A040& name, Value_14006A040& value, Arena_14006B2D0& allocator);   // 0x000000014006A040
union{unsigned long long nValue;unsigned int nSize;};union{const void* pData;unsigned long long nPacked;struct{unsigned int nAux;unsigned short nReserved,nFlags;};};};
// The fourth opaque argument remains live and is forwarded unchanged in R9.
// 0x00000001407C75D0
void sub_00000001407C75D0(void* pContext,Input_1407C75D0* pInput,long long nValue,void* pForwarded)
{
 Value_14006A040 tInteger;tInteger.nValue=nValue;tInteger.nPacked=0;
 Value_14006A040 tString={};tString.nFlags=0x405;
 tString.nPacked=(tString.nPacked&0xFFFF000000000000ull)|(unsigned long long)pInput->pData;
 tString.nSize=pInput->nSize;
 tInteger.nFlags=0x116;if(nValue>=0)tInteger.nFlags=0x196;
 if(!(0xFFFFFFFF00000000ull & nValue))tInteger.nFlags|=0x40;
 if(!(0xFFFFFFFF80000000ull & nValue))tInteger.nFlags|=0x20;
 ((Value_14006A040*)pContext)->AddMember(*(Value_14006A040*)(&tString), *(Value_14006A040*)(&tInteger), *(Arena_14006B2D0*)pForwarded);
}




