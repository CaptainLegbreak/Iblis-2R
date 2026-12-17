struct String_140035890{char* pData;unsigned long long nSize,nCapacity;char aBuffer[16];};
void sub_000000014005CDA0(String_140035890*,const char*,unsigned long long); // 0x000000014005CDA0
struct Array_1400B0BF0{String_140035890* pData;unsigned long long nSize,nCapacity;void Append(const String_140035890& tValue);};
void sub_000000014005CCC0(Array_1400B0BF0*,unsigned long long); // 0x000000014005CCC0
// 0x00000001400B0BF0
void Array_1400B0BF0::Append(const String_140035890& tValue){Array_1400B0BF0* pArray=this;long long nIndex=&tValue-pArray->pData;const String_140035890* pValue=&tValue;unsigned long long nCapacity=pArray->nCapacity&0x7FFFFFFFFFFFFFFFULL;if(pArray->nSize==nCapacity)sub_000000014005CCC0(pArray,nCapacity+1);String_140035890* pEnd=pArray->pData+pArray->nSize;if(nIndex<pArray->nSize)pValue=pArray->pData+nIndex;sub_000000014005CDA0(pEnd,pValue->pData,pValue->nSize);++pArray->nSize;}
