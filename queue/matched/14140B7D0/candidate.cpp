// Serializes a small lite message: field 1 (a 32-bit varint), field 2 (a 64-bit varint) and field 3 (a string) when
// present, then the unknown fields' raw bytes.
struct String_14074CA20
{
    char* pData;               // 0x00
    unsigned long long nSize;  // 0x08
};

struct Message_14140B7D0{void* pVtbl;void* pUnknownData;int nUnknownSize;char unknown14[0x30-0x14];unsigned int nHasBits;char unknown34[4];String_14074CA20* pName;unsigned long long nValue;unsigned char bFlag;bool HasBit(int bit)const{return(nHasBits>>bit)&1;}};
void sub_0000000140A6BA30(void* pTarget, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A6BC10(void* pTarget, unsigned long long nValue);   // 0x0000000140A6BC10
void sub_0000000140A7C730(int nField, const String_14074CA20* pValue, void* pOutput);   // 0x0000000140A7C730
void sub_0000000140A6B840(void* pTarget, void* pData, int nSize);   // 0x0000000140A6B840

// 0x000000014140B7D0
void sub_000000014140B7D0(Message_14140B7D0* p,void* output){if(p->HasBit(0)){unsigned char value=p->bFlag;sub_0000000140A6BA30(output,8);sub_0000000140A6BA30(output,value!=0);}if(p->HasBit(1))sub_0000000140A7C730(2,p->pName,output);if(p->HasBit(2)){unsigned long long value=p->nValue;sub_0000000140A6BA30(output,24);sub_0000000140A6BC10(output,value);}sub_0000000140A6B840(output,p->pUnknownData,p->nUnknownSize);}
