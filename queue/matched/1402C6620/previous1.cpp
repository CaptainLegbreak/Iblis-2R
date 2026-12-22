// Non-original JSON object/member prefixes and game difficulty values; low48-bit member pointer follows observed RapidJSON representation.
struct JsonValue{unsigned long long data,flags;};struct JsonMember{JsonValue name,value;};struct JsonObject{unsigned count,capacity;unsigned long long members;};struct Context{void* data;};struct Values{unsigned long long normal,nightmare,hell;};
JsonMember** sub_0000000140069470(JsonObject*,JsonMember**,const void*); // 0x0000000140069470
unsigned long long sub_00000001402C5210(void*,JsonValue*,unsigned long long); // 0x00000001402C5210
__forceinline JsonValue* FindValue(JsonObject* object,const char* name){JsonMember* output;auto at=*sub_0000000140069470(object,&output,name);auto end=(JsonMember*)(object->members&0xffffffffffffULL)+object->count;return at!=end?&at->value:nullptr;}
// 0x00000001402C6620
void sub_00000001402C6620(Context* context,JsonObject* json,Values* values){auto value=FindValue(json,"normal");if(value)values->normal=sub_00000001402C5210(context->data,value,values->normal);value=FindValue(json,"nightmare");if(value)values->nightmare=sub_00000001402C5210(context->data,value,values->nightmare);value=FindValue(json,"hell");if(value)values->hell=sub_00000001402C5210(context->data,value,values->hell);}


