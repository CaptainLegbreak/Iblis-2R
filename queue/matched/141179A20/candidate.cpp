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

struct Message_141179A20{void*vtbl;UnknownRef_1411762A0 unknown;unsigned hasBits;char pad[4];int f2,f3,f4,f5;bool HasBit(int n)const{return(hasBits>>n)&1;}};
// non-original: inferred generated-message fields; ordinary HasBit accessor mirrors verified sibling1411762A0.
// 0x141179A20
void sub_0000000141179A20(Message_141179A20*p,void*out){if(p->HasBit(0))sub_0000000140A7C490(2,p->f2,out);if(p->HasBit(1))sub_0000000140A7C490(3,p->f3,out);if(p->HasBit(2))sub_0000000140A7C490(4,p->f4,out);if(p->HasBit(3))sub_0000000140A7C490(5,p->f5,out);if(p->unknown.pNode&&p->unknown.pNode->pData)p->unknown.Forward(out);}
