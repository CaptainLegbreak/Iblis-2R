// Non-original JSON object/member prefixes and game difficulty values; low48-bit member pointer follows observed RapidJSON representation.
struct JsonValue{unsigned long long data,flags;};struct JsonMember{JsonValue name,value;};struct JsonObject{unsigned count,capacity;unsigned long long members;};struct Context{void* data;};struct Values{unsigned long long normal,nightmare,hell;};
JsonMember** FindMember(JsonObject*,JsonMember**,const void*); // 0x0000000140066420
unsigned long long sub_000000014027C0E0(void*,JsonValue*,unsigned long long); // 0x000000014027C0E0
__forceinline JsonValue* FindValue(JsonObject* object,const char* name){JsonMember* output;auto at=*FindMember(object,&output,name);auto end=(JsonMember*)(object->members&0xffffffffffffULL)+object->count;return at!=end?&at->value:nullptr;}
// 0x000000014027D390
void sub_000000014027D390(Context* context,JsonObject* json,Values* values){auto value=FindValue(json,"normal");if(value)values->normal=sub_000000014027C0E0(context->data,value,values->normal);value=FindValue(json,"nightmare");if(value)values->nightmare=sub_000000014027C0E0(context->data,value,values->nightmare);value=FindValue(json,"hell");if(value)values->hell=sub_000000014027C0E0(context->data,value,values->hell);}


