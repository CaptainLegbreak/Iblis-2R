// Serializes a small lite message: field 1 (a 32-bit varint), field 2 (a 64-bit varint) and field 3 (a string) when
// present, then the unknown fields' raw bytes.
struct String_1406DCD20
{
    char* pData;               // 0x00
    unsigned long long nSize;  // 0x08
};

struct Message_14137C9B0{void* pVtbl;void* pUnknownData;int nUnknownSize;char unknown14[0x30-0x14];unsigned int nHasBits;char unknown34[4];String_1406DCD20* pName;unsigned long long nValue;unsigned char bFlag;bool HasBit(int bit)const{return(nHasBits>>bit)&1;}};
void sub_00000001409F1D20(void* pTarget, int nValue);   // 0x00000001409F1D20
void sub_00000001409F1F00(void* pTarget, unsigned long long nValue);   // 0x00000001409F1F00
void sub_0000000140A02A20(int nField, const String_1406DCD20* pValue, void* pOutput);   // 0x0000000140A02A20
void sub_00000001409F1B30(void* pTarget, void* pData, int nSize);   // 0x00000001409F1B30

// 0x000000014137C9B0
void sub_000000014137C9B0(Message_14137C9B0* p,void* output){if(p->HasBit(0)){unsigned char value=p->bFlag;sub_00000001409F1D20(output,8);sub_00000001409F1D20(output,value!=0);}if(p->HasBit(1))sub_0000000140A02A20(2,p->pName,output);if(p->HasBit(2)){unsigned long long value=p->nValue;sub_00000001409F1D20(output,24);sub_00000001409F1F00(output,value);}sub_00000001409F1B30(output,p->pUnknownData,p->nUnknownSize);}
