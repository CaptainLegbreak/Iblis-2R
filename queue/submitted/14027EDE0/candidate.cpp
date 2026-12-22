// iblis: std:c++17
struct IAllocator_415AEB00;
struct AllocatorVtbl { void* slot0; void* (*Alloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long); void* slots[2]; void (*Free)(IAllocator_415AEB00*,void*); };
struct IAllocator_415AEB00 { AllocatorVtbl* pVtbl; };
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Node{Node*next;unsigned key;};struct Map{unsigned long long capacity;Node**buckets;unsigned long long size;void*other;};struct PlayerData{char pad[0x220];Map maps[3];};struct Unit{int type;char pad4[12];PlayerData*data;};
inline Map* GetMaps(PlayerData*data){Map*result=nullptr;if(!data)return result;
result=data->maps;
return result;}
inline Map* GetMap(Unit*u,unsigned char which){if(u->type!=0)return nullptr;Map*map=GetMaps(u->data);if(!map)return nullptr;switch(which){case 0:return map;case 1:return map+1;case 2:return map+2;default:return nullptr;}}
inline unsigned long long Hash(unsigned key){unsigned long long h=key;h*=0xff51afd7ed558ccdull;h^=h>>33;h*=0xc4ceb9fe1a85ec53ull;h^=h>>33;return h;}
// 0x000000014027EDE0
void sub_000000014027EDE0(Unit*unit,unsigned char which,unsigned key){auto map=GetMap(unit,which);if(!map||!map->buckets)return;auto slot=&map->buckets[Hash(key)&(map->capacity-1)];auto scan=*slot;while(scan){if(key==scan->key)break;slot=&scan->next;scan=scan->next;}auto node=*slot;if(node){auto next=node->next;auto a=sub_0000000140BB4BD0();a->pVtbl->Free(a,node);*slot=next;--map->size;}}
