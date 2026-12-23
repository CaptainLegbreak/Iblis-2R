// Non-original minimal unit path prefix and observed48-byte spawn argument view.
struct D2UnitStrc{int type;char pad[0x34];void* path;};struct Owner;struct D2SummonArgStrc{unsigned long long kind;D2UnitStrc* owner;unsigned short id,zero;int flags,mode,x,y,reserved;void* tail;};
struct D2GameStrc;
D2UnitStrc* sub_00000001403B4DD0(D2GameStrc* pGame, D2SummonArgStrc* pArg);   // 0x00000001403B4DD0
void sub_0000000140281150(D2UnitStrc*,Owner*); // 0x0000000140281150
// iblis: differs submitted281150 actual definition is void(D2UnitStrc*,Owner*); earlier opaque void*,int declaration truncates observed owner pointer.
inline int X(D2UnitStrc* u){switch(u->type){case 2:case 4:case 5:return *(int*)((char*)u->path+0x10);default:if(u->path)return *(unsigned short*)((char*)u->path+2);return 0;}}
inline int Y(D2UnitStrc* u){switch(u->type){case 2:case 4:case 5:return *(int*)((char*)u->path+0x14);default:if(u->path)return *(unsigned short*)((char*)u->path+6);return 0;}}
// 0x0000000140472040
int sub_0000000140472040(void* context,D2UnitStrc* owner,unsigned short id){int x=X(owner),y=Y(owner);D2SummonArgStrc args;args.kind=8;args.zero=0;args.tail=nullptr;args.owner=owner;args.id=id;args.flags=0;args.mode=14;args.x=x;args.y=y;args.reserved=0;auto unit=sub_00000001403B4DD0((D2GameStrc*)context, &args);if(!unit)return 0;sub_0000000140281150(unit,(Owner*)owner);return 1;}
