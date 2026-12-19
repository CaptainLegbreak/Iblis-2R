struct String_14074CA20;
struct Message {void* vtable;struct Unknown_14074CA20*unknown;unsigned flags;unsigned pad;String_14074CA20*text;unsigned long long value;int code;};struct Unknown_14074CA20{unsigned long long capacity,count;};
void sub_0000000140A6BA30(void*,int); // 0x0000000140A6BA30
void sub_0000000140A6BC10(void*,unsigned long long); // 0x0000000140A6BC10
void sub_0000000140A7C730(int,const String_14074CA20*,void*); // 0x0000000140A7C730
void Forward(Unknown_14074CA20**,void*); // 0x0000000140A6CB10
inline bool Flag(const Message*self,unsigned bit){return (unsigned char)(self->flags>>bit)&1;}
// Inferred generated message serializer; observed scalar fields and optional has-bits retained.
// 0x0000000140758860
void sub_0000000140758860(const Message*self,void*out){if(Flag(self,0)){int code=self->code;sub_0000000140A6BA30(out,8);sub_0000000140A6BA30(out,code);}if(Flag(self,1))sub_0000000140A7C730(2,self->text,out);if(Flag(self,2)){auto value=self->value;sub_0000000140A6BA30(out,24);sub_0000000140A6BC10(out,value);}if(self->unknown && self->unknown->count)Forward(const_cast<Unknown_14074CA20**>(&self->unknown),out);}


