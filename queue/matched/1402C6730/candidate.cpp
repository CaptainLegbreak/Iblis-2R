struct JsonValue{unsigned long long data,flags;};struct JsonMember{JsonValue name,value;};struct JsonObject{unsigned count,capacity;unsigned long long members;};struct Context{void* data;};struct Values{unsigned long long normal,nightmare,hell;};
struct JsonLoad6730{Context* context;};struct Modes6730{Values expansion,rotw;};
JsonMember** sub_0000000140069470(JsonObject*,JsonMember**,const void*); // 0x0000000140069470
void sub_00000001402C6620(Context*,JsonObject*,Values*); // 0x00000001402C6620
// JSON value/object share the observed 16-byte representation; the difficulty parser is passed the member value as its object prefix.
__forceinline JsonValue* FindValue(JsonObject* object,const char* name){JsonMember* output;auto at=*sub_0000000140069470(object,&output,name);auto end=(JsonMember*)(object->members&0xffffffffffffULL)+object->count;return at!=end?&at->value:nullptr;}
// Non-original minimal JSON representations match the verified difficulty parser's low48-bit member convention.
// 0x00000001402C6730
void sub_00000001402C6730(JsonLoad6730* loader,JsonObject* object,Modes6730* modes){auto value=FindValue(object,"expansion");if(value)sub_00000001402C6620(loader->context,(JsonObject*)value,&modes->expansion);value=FindValue(object,"rotw");if(value)sub_00000001402C6620(loader->context,(JsonObject*)value,&modes->rotw);}

