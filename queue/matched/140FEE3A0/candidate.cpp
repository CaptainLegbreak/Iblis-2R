// iblis: std:c++17
#include <cstring>
struct Buffer{char* data;unsigned count,stride;};
struct Result{unsigned char bytes[8];float Value()const{float value;std::memcpy(&value,bytes+4,4);return value;}};
struct Provider{virtual void Slot0();virtual Result* Read(Result*);};
// non-original: opaque8B returned-value representation is bounded by native output slot20..28 and observed payload+4. Physical output-return pointer retained; original value class identity unproved.
// 0x0000000140FEE3A0
bool sub_0000000140FEE3A0(void*,Buffer* buffer,unsigned begin,unsigned end,Provider* provider){if(!provider||!buffer->data||!buffer->count)return false;unsigned n=end-begin;unsigned stride=buffer->stride;const unsigned& strideRef = stride;
unsigned initial=begin*strideRef;auto destination=buffer->data+initial;Result result;float value=provider->Read(&result)->Value();for(unsigned i=0;i<n;++i){unsigned offset=i*strideRef;*reinterpret_cast<float*>(destination+offset)=value;}return true;}

