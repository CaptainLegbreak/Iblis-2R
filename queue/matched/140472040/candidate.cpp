// Non-original minimal unit path prefix and observed48-byte spawn argument view.
struct Unit{int type;char pad[0x34];void* path;};struct Owner;struct Spawn{unsigned long long kind;Unit* owner;unsigned short id,zero;int flags,mode,x,y,reserved;void* tail;};
Unit* sub_00000001403B4DD0(void*,Spawn*); // 0x00000001403B4DD0
void sub_0000000140281150(Unit*,Owner*); // 0x0000000140281150
// iblis: differs submitted281150 actual definition is void(Unit*,Owner*); earlier opaque void*,int declaration truncates observed owner pointer.
inline int X(Unit* u){switch(u->type){case 2:case 4:case 5:return *(int*)((char*)u->path+0x10);default:if(u->path)return *(unsigned short*)((char*)u->path+2);return 0;}}
inline int Y(Unit* u){switch(u->type){case 2:case 4:case 5:return *(int*)((char*)u->path+0x14);default:if(u->path)return *(unsigned short*)((char*)u->path+6);return 0;}}
// 0x0000000140472040
int sub_0000000140472040(void* context,Unit* owner,unsigned short id){int x=X(owner),y=Y(owner);Spawn args;args.kind=8;args.zero=0;args.tail=nullptr;args.owner=owner;args.id=id;args.flags=0;args.mode=14;args.x=x;args.y=y;args.reserved=0;auto unit=sub_00000001403B4DD0(context,&args);if(!unit)return 0;sub_0000000140281150(unit,(Owner*)owner);return 1;}
