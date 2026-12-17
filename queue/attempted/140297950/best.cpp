struct Unit_140254A60{int type;int cls;int id;};
struct Entry_140254A60{char p[0x20];int id;};
struct Context297950{char p[8];int id;char p2[4];void* data;};
Entry_140254A60* sub_0000000140254A60(Unit_140254A60*,int); // 0x0000000140254A60
Entry_140254A60* sub_0000000140253420(int,int,int,int); // 0x0000000140253420
void sub_0000000140253E30(Unit_140254A60*,Entry_140254A60*,int); // 0x0000000140253E30
void sub_000000014029D1C0(Unit_140254A60*,int,int); // 0x000000014029D1C0
void sub_0000000140255AD0(Entry_140254A60*,void*); // 0x0000000140255AD0
// Non-original partial owner/entry views. Opaque payload callee declaration only, no protected-body reconstruction.
// 0x0000000140297950
Entry_140254A60* sub_0000000140297950(Context297950* context,Unit_140254A60** owner,void* unused,int* level,bool* created){auto unit=*owner;int value=*level;auto result=sub_0000000140254A60(unit,context->id);if(!result){result=sub_0000000140253420(2,value,unit?unit->type:6,unit?unit->id:-1);if(!result)return nullptr;sub_0000000140253E30(unit,result,1);result->id=context->id;sub_000000014029D1C0(unit,context->id,1);sub_0000000140255AD0(result,context->data);*created=true;}return result;}
