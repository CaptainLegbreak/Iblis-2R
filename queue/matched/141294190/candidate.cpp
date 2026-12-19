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

void sub_0000000140A6BC10(void*,unsigned long long); // 0x140A6BC10
struct Message_141294190{void*vtbl;UnknownRef_1411762A0 unknown;unsigned flags,cached;unsigned char flag;char pad[3];int value;bool HasBit(int i)const{return(flags>>i)&1;}};
// non-original: inferred bool/int generated-message fields; scalar snapshots preserve write-tag/read ordering.
// 0x141294190
void sub_0000000141294190(Message_141294190*p,void*out){if(p->HasBit(0)){unsigned char flag=p->flag;sub_0000000140A6BA30(out,8);sub_0000000140A6BA30(out,flag!=0);}if(p->HasBit(1)){long long value=p->value;sub_0000000140A6BA30(out,16);if((int)value<0)sub_0000000140A6BC10(out,(unsigned long long)value);else sub_0000000140A6BA30(out,(int)value);}if(p->unknown.pNode&&p->unknown.pNode->pData)p->unknown.Forward(out);}

