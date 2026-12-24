struct Input_140756A60{const void* pData;unsigned int nSize;};
struct Arena_140085570;
struct Value_140084F50{
    Value_140084F50& AddMember(Value_140084F50& name, Value_140084F50& value, Arena_140085570& allocator);   // 0x0000000140084F50
union{unsigned long long nValue;unsigned int nSize;};union{const void* pData;unsigned long long nPacked;struct{unsigned int nAux;unsigned short nReserved,nFlags;};};};
// The fourth opaque argument remains live and is forwarded unchanged in R9.
// 0x0000000140756A60
void sub_0000000140756A60(void* pContext,Input_140756A60* pInput,long long nValue,void* pForwarded)
{
 Value_140084F50 tInteger;tInteger.nValue=nValue;tInteger.nPacked=0;
 Value_140084F50 tString={};tString.nFlags=0x405;
 tString.nPacked=(tString.nPacked&0xFFFF000000000000ull)|(unsigned long long)pInput->pData;
 tString.nSize=pInput->nSize;
 tInteger.nFlags=0x116;if(nValue>=0)tInteger.nFlags=0x196;
 if(!(0xFFFFFFFF00000000ull & nValue))tInteger.nFlags|=0x40;
 if(!(0xFFFFFFFF80000000ull & nValue))tInteger.nFlags|=0x20;
 ((Value_140084F50*)pContext)->AddMember(*(Value_140084F50*)(&tString), *(Value_140084F50*)(&tInteger), *(Arena_140085570*)pForwarded);
}




