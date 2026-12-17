struct Holder{char gap0[0x58];unsigned kind;char gap5C[0xD4];unsigned long long*data;unsigned size;};
struct Result{bool truncated,unknown;int error;Result(bool t):truncated(t),unknown(false),error(0){}};
struct Context{Result* Get(Result*,Holder*,unsigned*,unsigned long long*);};
// non-original: explicit physical Win64 member entry models proven RCX context/RDX output/RAX returned output pointer, preserving actual8-byte status fields.
// 0x0000000140A16950
Result* Context::Get(Result*result,Holder*source,unsigned*count,unsigned long long*out){if(source->kind!=0x148){*count=0;result->truncated=false;result->unknown=false;result->error=0;return result;}unsigned total=source->size;auto data=source->data;bool truncated;if(out){unsigned requested=*count;*count=requested<total?requested:total;for(unsigned n=0;n<*count;++n)out[n]=data[n];truncated=requested<total;}else {*count=total;truncated=false;}result->truncated=truncated;result->unknown=false;result->error=0;return result;}



