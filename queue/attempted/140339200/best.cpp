// Non-original observed reverse-prune row/control prefixes and real shared row erasure boundaries.
// Non-original opaqueValue alternative preserves the780B extent and8B pointer alignment proved by334990.
union Value{char bytes[0x780];void* pointer;};struct Row{int key,id,coordinate;unsigned char flag;char gap[3];Value value;};struct Array{Row* data;unsigned long long count,capacity;};struct SmallRow{int key;char gap[8];unsigned char flag;char pad[3];};struct SmallArray{SmallRow* data;unsigned long long count,capacity;};struct Owner{char pad[0x5820];SmallArray small;char gap[0x370];Array rows;void PruneCancelled();};
Row* sub_00000001403392D0(Array*,Row*); // 0x00000001403392D0
void sub_0000000140338B60(Owner*,int); // 0x0000000140338B60
void sub_0000000140339140(Owner*); // 0x0000000140339140
// 0x0000000140339200
void Owner::PruneCancelled(){auto owner=this;for(int i=(int)owner->rows.count-1;i>=0;--i){if(owner->rows.data[i].flag==1)sub_00000001403392D0(&owner->rows,owner->rows.data+i);}for(long long i=(int)owner->small.count-1;i>=0;--i){if(owner->small.data[i].flag==1)sub_0000000140338B60(owner,owner->small.data[i].key);}sub_0000000140339140(owner);}
