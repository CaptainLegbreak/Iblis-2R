#include <intrin.h>
struct Decoder{char prefix[0x18];unsigned char* input;char gap20[8];unsigned count;unsigned pad;unsigned* output;};
int sub_00000001409EB0C0(Decoder*,unsigned,void*); // 0x00000001409EB0C0
// Inferred packed11B record to zero-terminated24-bit codepoint conversion.
// 0x00000001409EB8B0
unsigned* sub_00000001409EB8B0(Decoder* self,void* context){unsigned count=self->count;auto input=self->input+10;/* non-original: compiler boundary preserves pre-allocation input snapshot. */ _ReadWriteBarrier();if(sub_00000001409EB0C0(self,count+1,context))return nullptr;auto result=self->output;unsigned index=0;if(count){auto out=result;unsigned long long remaining=count;index=count;do{*out++=((static_cast<unsigned>(input[0])<<8)|input[1])<<8|input[2];input+=11;}while(--remaining);}result[index]=0;return result;}



