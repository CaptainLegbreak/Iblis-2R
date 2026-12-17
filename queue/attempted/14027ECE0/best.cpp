// Non-original chronicle prefix/hash-table and pointer-bearing value-view models.
struct Value{unsigned item;unsigned char type,pad;unsigned short value;unsigned time;};
struct Node{Node* next;unsigned key;Value value;};struct Table;struct Range{void* first;void* last;void* end;};
union Entry{struct{unsigned key,item;unsigned char type,pad;unsigned short value;unsigned time;};void* pointerView;};
struct Table{unsigned long long capacity;Node** buckets;char p[16];Range Insert(Entry*); // 0x00000001402DF900
};
struct Chronicle{Table tables[3];};struct Data{char pad[0x220];Chronicle chronicle;};struct Unit{int type;char pad[0xc];Data* data;};
void sub_0000000140BD1C10(const char*,int,const char*,int,const char*,...); // 0x0000000140BD1C10
namespace ChroniclePrivate { static __declspec(noinline) Value* Lookup(Chronicle*,unsigned char,unsigned); }
// Full actual direct-callee hash lookup, reconstructed from its complete covered body; private boundary retains proven clobbers.
// 0x00000001402DDC70
Value* ChroniclePrivate::Lookup(Chronicle* owner,unsigned char type,unsigned key){Table* table=&owner->tables[0];switch(type){case 0:break;case 1:table+=1;break;case 2:table+=2;break;default:return nullptr;}if(!table)return nullptr;auto capacity=table->capacity;auto buckets=table->buckets;if(!buckets)return nullptr;unsigned long long hash=key;hash^=hash>>33;hash*=0xff51afd7ed558ccdull;hash^=hash>>33;hash*=0xc4ceb9fe1a85ec53ull;hash^=hash>>33;Node** link=&buckets[hash&(capacity-1)];for(Node* node=*link;node&&node->key!=key;node=*link)link=&node->next;auto node=*link;if(node)return &node->value;return nullptr;}
// 0x000000014027ECE0
bool sub_000000014027ECE0(Unit* unit,unsigned char type,unsigned item,unsigned short value,unsigned time){if(unit->type!=0)return false;auto data=unit->data;Chronicle* owner=nullptr;if(data)owner=&data->chronicle;if(!owner)return false;if(ChroniclePrivate::Lookup(owner,type,item)){sub_0000000140BD1C10("Chronicle",4,"<>",0,"Detected duplicate chronicle entry: type=%u itemClass=%u",(unsigned)type,item);return false;}Table* table=nullptr;switch(type){case 0:table=&owner->tables[0];break;case 1:table=&owner->tables[1];break;case 2:table=&owner->tables[2];break;default:break;}if(table){Entry entry;entry.key=item;entry.item=item;entry.type=type;entry.value=value;entry.time=time;table->Insert(&entry);}return true;}
