// Explicit non-original physical virtual-slot views; only actual accessed fields and slots are represented.
struct Interface_141C1C470;struct Description_ATTR;
struct Interface_141C1C470_VTable{void*unused[0x3b8/8];bool*(*Create)(Interface_141C1C470*,void**,Description_ATTR*,void**);};
struct Interface_141C1C470{Interface_141C1C470_VTable*vtbl;};
extern Interface_141C1C470*g_0000000141C1C470; // 0x0000000141C1C470
struct Element_ATTR{unsigned index;unsigned char kind;unsigned flags;const char*name;int value;};
struct Description_ATTR{unsigned width;bool flag;unsigned count;Element_ATTR*elements;};
struct Data_ATTR{unsigned count,second;unsigned long long unknown8;void*resource;};
struct Context_ATTR{char prefix[16];void*argument;};
struct Binding_ATTR;struct BindingTable_ATTR{void*unused[0x298/8];void(*Set)(Binding_ATTR*,unsigned,void*,void*,unsigned,unsigned);};struct Binding_ATTR{BindingTable_ATTR*table;};
struct Device_ATTR{char prefix[0x20];Binding_ATTR binding;};struct Owner_ATTR{void*unknown;Device_ATTR*device;};
// 0x0000000140953CB0
void sub_0000000140953CB0(void*self,Context_ATTR*context,Owner_ATTR*owner,Data_ATTR*data,void*unused5,unsigned*index,unsigned unused7,int value){if(data->count>0){if(!data->resource){Element_ATTR element;element.index=*index;element.kind=56;element.flags=0;element.name="ATTR";element.value=value;Description_ATTR desc;desc.flag=false;desc.count=1;desc.elements=&element;desc.width=16;if(*g_0000000141C1C470->vtbl->Create(g_0000000141C1C470,&self,&desc,&data->resource))data->resource=nullptr;}auto binding=&owner->device->binding;binding->table->Set(binding,*index,data->resource,context->argument,data->second,data->count);++*index;}}
