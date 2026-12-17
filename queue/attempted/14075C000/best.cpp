// Actual previously audited protobuf unknown-field chain, with static global qualified names so every marked emitted helper is freshly compared. Known673-byte Size helper has31 register bytes unresolved; do not certify a caller past that gate.
// Complete checked private library chain for caller register-preservation modelling; no helper claim or middleware target submission.

struct Unknown_14074CA20;
struct UnknownText_11AD2E0{void*data;unsigned int size;};
struct UnknownField_11AD2E0{unsigned int number,type;union{unsigned long long value;UnknownText_11AD2E0*text;Unknown_14074CA20**group;};};
struct Unknown_14074CA20{UnknownField_11AD2E0*data;unsigned long long size;};
__declspec(noinline)
// 0x0000000140A6C3E0
static int UnknownCount_11AD2E0(Unknown_14074CA20**pp){auto p=*pp;if(!p)return 0;return(int)p->size;}
__declspec(noinline)
// 0x0000000140A6BCC0
static int UnknownVar64_11AD2E0(unsigned long long value){if(value<0x800000000ull){if(value<0x80)return 1;if(value<0x4000)return 2;if(value<0x200000)return 3;return value<0x10000000?4:5;}if(value<0x40000000000ull)return 6;if(value<0x2000000000000ull)return 7;if(value<0x100000000000000ull)return 8;return value<0x8000000000000000ull?9:10;}
inline int Varint_11AD2E0(unsigned int value){if(value<0x80)return 1;if(value<0x4000)return 2;if(value<0x200000)return 3;return value<0x10000000?4:5;}
__declspec(noinline)
// 0x0000000140A6CFB0
static int UnknownFieldsSize(Unknown_14074CA20**pp){unsigned int total=0;for(int i=0;i<UnknownCount_11AD2E0(pp);++i){auto&field=(*pp)->data[i];switch(field.type){case 0:total+=Varint_11AD2E0(field.number<<3)+UnknownVar64_11AD2E0(field.value);break;case 1:total+=4;total+=Varint_11AD2E0((field.number<<3)|5);break;case 2:total+=8;total+=Varint_11AD2E0((field.number<<3)|1);break;case 3:total+=Varint_11AD2E0((field.number<<3)|2);{auto length=field.text->size;total+=Varint_11AD2E0(length)+length;}break;case 4:total+=Varint_11AD2E0((field.number<<3)|3)+UnknownFieldsSize(field.group);total+=Varint_11AD2E0((field.number<<3)|4);break;}}return(int)total;}


inline int IntSize_75C000(int value){if(value<0)return 10;return Varint_11AD2E0((unsigned)value);}
struct Message_75C000{void*table;mutable Unknown_14074CA20*unknown;unsigned int flags;mutable int cached;UnknownText_11AD2E0*text;unsigned int first;int second,third,fourth;bool Has0()const{return(flags&1)!=0;}bool Has1()const{return(flags&2)!=0;}bool Has2()const{return(flags&4)!=0;}bool Has3()const{return(flags&8)!=0;}bool Has4()const{return(flags&16)!=0;}int ByteSize()const;};
// Inferred game-generated protobuf message ByteSize. Logical field identities are unknown; complete observed wire widths/has-bits/cache and actual unknown-field chain retained, with no caller clobber fiction.
// 0x000000014075C000
int Message_75C000::ByteSize()const{unsigned int total=0;if(flags&0xff){if(Has0()){total=Varint_11AD2E0(first);++total;}if(Has1()){auto length=text->size;const unsigned int bytes=Varint_11AD2E0(length)+length;++total;total+=bytes;}if(Has2()){auto bytes=IntSize_75C000(second);++total;total+=bytes;}if(Has3()){auto bytes=IntSize_75C000(third);++total;total+=bytes;}if(Has4()){auto bytes=IntSize_75C000(fourth);++total;total+=bytes;}}if(unknown&&unknown->size)total+=UnknownFieldsSize(&unknown);cached=total;return total;}
