void sub_0000000140A6BA30(void*,int); // 0x0000000140A6BA30
// Writes the message to the output stream: field 1 and field 2 (both 32-bit) when present, then any unknown fields.
void sub_0000000140A7C490(int nKind, int nId, void* pEvent);   // 0x0000000140A7C490

struct UnknownNode_1411762A0
{
    void* p0;
    void* pData;   // 0x08
};

struct UnknownRef_1411762A0
{
    UnknownNode_1411762A0* pNode;
    void Forward(void* pOutput);   // 0x0000000140A6CB10
};

struct String_14074CA20;
void sub_0000000140A7C730(int,const String_14074CA20*,void*); // 0x140A7C730
struct Message_1411848D0{void*vtbl;UnknownRef_1411762A0 unknown;unsigned hasBits;char pad[4];const String_14074CA20*first,*second;int value;bool HasBit(int n)const{return(hasBits>>n)&1;}};
// non-original: inferred generated-message string/int fields, canonical runtime helper declarations retained.
// 0x1411848D0
void sub_00000001411848D0(Message_1411848D0*p,void*out){if(p->HasBit(0))sub_0000000140A7C730(1,p->first,out);if(p->HasBit(1)){int value=p->value;sub_0000000140A6BA30(out,16);sub_0000000140A6BA30(out,value);}if(p->HasBit(2))sub_0000000140A7C730(3,p->second,out);if(p->unknown.pNode&&p->unknown.pNode->pData)p->unknown.Forward(out);}
