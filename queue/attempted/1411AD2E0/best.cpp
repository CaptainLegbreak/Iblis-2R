// Complete checked private library chain for caller register-preservation modelling; no helper claim or middleware target submission.
namespace {
struct Unknown_14074CA20;
struct UnknownText_11AD2E0{void*data;unsigned int size;};
struct UnknownField_11AD2E0{unsigned int number,type;union{unsigned long long value;UnknownText_11AD2E0*text;Unknown_14074CA20**group;};};
struct Unknown_14074CA20{UnknownField_11AD2E0*data;unsigned long long size;};
__declspec(noinline)
// 0x0000000140A6C3E0
static int UnknownCount_11AD2E0(Unknown_14074CA20**pp){auto p=*pp;return p?(int)p->size:0;}
__declspec(noinline)
// 0x0000000140A6BCC0
static int UnknownVar64_11AD2E0(unsigned long long value){if(value<0x800000000ull){if(value<0x80)return 1;if(value<0x4000)return 2;if(value<0x200000)return 3;return value<0x10000000?4:5;}if(value<0x40000000000ull)return 6;if(value<0x2000000000000ull)return 7;if(value<0x100000000000000ull)return 8;return value<0x8000000000000000ull?9:10;}
inline unsigned int Varint_11AD2E0(unsigned int value){if(value<0x80)return 1;if(value<0x4000)return 2;if(value<0x200000)return 3;return value<0x10000000?4:5;}
__declspec(noinline)
// 0x0000000140A6CFB0
static int UnknownFieldsSize(Unknown_14074CA20**pp){unsigned int total=0;for(int i=0;i<UnknownCount_11AD2E0(pp);++i){auto&field=(*pp)->data[i];switch(field.type){case 0:total+=Varint_11AD2E0(field.number<<3)+UnknownVar64_11AD2E0(field.value);break;case 1:total+=4;total+=Varint_11AD2E0((field.number<<3)|5);break;case 2:total+=8;total+=Varint_11AD2E0((field.number<<3)|1);break;case 3:total+=Varint_11AD2E0((field.number<<3)|2);{auto length=field.text->size;total+=Varint_11AD2E0(length)+length;}break;case 4:total+=Varint_11AD2E0((field.number<<3)|3)+UnknownFieldsSize(field.group);total+=Varint_11AD2E0((field.number<<3)|4);break;}}return(int)total;}
}
struct Text_11AD2E0{void*data;unsigned int size;};
struct Message_11AD2E0{void*vtable;Unknown_14074CA20*unknown;unsigned int flags;mutable int cached;Text_11AD2E0*text;};
// Non-original inferred generated-message size prefix and uint32 length arithmetic.
// 0x00000001411AD2E0
int sub_00000001411AD2E0(Message_11AD2E0*p){int total=0;unsigned int flags=p->flags;if((unsigned char)flags){total=(flags&1)?5:0;if((unsigned char)(flags>>1)&1){++total;unsigned int length=p->text->size;total+=length;total+=Varint_11AD2E0(length);}}if(p->unknown&&p->unknown->size)total+=UnknownFieldsSize(&p->unknown);p->cached=total;if((unsigned int)total<0x80)return total+1;int size=2;if((unsigned int)total>=0x4000){if((unsigned int)total<0x200000)size=3;else size=(unsigned int)total<0x10000000?4:5;}return total+size;}
