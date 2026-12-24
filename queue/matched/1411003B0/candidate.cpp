void sub_00000001409F1D20(void*,int); // 0x00000001409F1D20
// Writes the message to the output stream: field 1 and field 2 (both 32-bit) when present, then any unknown fields.
void sub_0000000140A02780(int nKind, int nId, void* pEvent);   // 0x0000000140A02780

struct UnknownNode_1410F1DF0
{
    void* p0;
    void* pData;   // 0x08
};

struct UnknownRef_1410F1DF0
{
    UnknownNode_1410F1DF0* pNode;
    void Forward(void* pOutput);   // 0x00000001409F2E00
};

struct String_1406DCD20;
void sub_0000000140A02A20(int,const String_1406DCD20*,void*); // 0x140A02A20
struct Message_1411003B0{void*vtbl;UnknownRef_1410F1DF0 unknown;unsigned hasBits;char pad[4];const String_1406DCD20*first,*second;int value;bool HasBit(int n)const{return(hasBits>>n)&1;}};
// non-original: inferred generated-message string/int fields, canonical runtime helper declarations retained.
// 0x1411003B0
void sub_00000001411003B0(Message_1411003B0*p,void*out){if(p->HasBit(0))sub_0000000140A02A20(1,p->first,out);if(p->HasBit(1)){int value=p->value;sub_00000001409F1D20(out,16);sub_00000001409F1D20(out,value);}if(p->HasBit(2))sub_0000000140A02A20(3,p->second,out);if(p->unknown.pNode&&p->unknown.pNode->pData)p->unknown.Forward(out);}
