#include <intrin.h>
struct HashSet140B33980;struct Key140B33980;
bool sub_0000000140B33980(const HashSet140B33980*,const Key140B33980*); // 0x0000000140B33980
void sub_0000000140BD1C10(const char*,int,const char*,int,const char*,...); // 0x0000000140BD1C10
struct Output{char prefix[8];bool excluded;bool selected;char gapA[0x1A];};
struct Parent{char prefix[0x48];HashSet140B33980* unused;};
struct Scanner{Parent* parent;void* scanner;unsigned flags;};
bool sub_0000000140B40350(void*,Scanner*,Output*); // 0x0000000140B40350
// 0x0000000140B2D9A0
bool sub_0000000140B2D9A0(Scanner* self,Output* output){if(!self){sub_0000000140BD1C10("tact",4,"<>",0,"Unable to scan next file manifest scanner entry. Invalid tact instance.");return false;}auto parent=self->parent;unsigned char enabled=static_cast<unsigned char>(self->flags>>3)&1;bool success=sub_0000000140B40350(self->scanner,self,output);bool selected=success&&!output->excluded&&enabled?sub_0000000140B33980(reinterpret_cast<HashSet140B33980*>(reinterpret_cast<char*>(parent)+0x48),reinterpret_cast<Key140B33980*>(reinterpret_cast<char*>(output)+0x24)):false;// non-original: compiler publication boundary preserves observed output store before register restoration.
output->selected=selected; _ReadWriteBarrier();return success;}



