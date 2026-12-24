#include <intrin.h>
struct HashSet140AB99C0;struct Key140AB99C0;
bool sub_0000000140AB99C0(const HashSet140AB99C0*,const Key140AB99C0*); // 0x0000000140AB99C0
void sub_0000000140B57020(const char*,int,const char*,int,const char*,...); // 0x0000000140B57020
struct Output{char prefix[8];bool excluded;bool selected;char gapA[0x1A];};
struct Parent{char prefix[0x48];HashSet140AB99C0* unused;};
struct Scanner{Parent* parent;void* scanner;unsigned flags;};
bool sub_0000000140AC6390(void*,Scanner*,Output*); // 0x0000000140AC6390
// 0x0000000140AB3900
bool sub_0000000140AB3900(Scanner* self,Output* output){if(!self){sub_0000000140B57020("tact",4,"<>",0,"Unable to scan next file manifest scanner entry. Invalid tact instance.");return false;}auto parent=self->parent;unsigned char enabled=static_cast<unsigned char>(self->flags>>3)&1;bool success=sub_0000000140AC6390(self->scanner,self,output);bool selected=success&&!output->excluded&&enabled?sub_0000000140AB99C0(reinterpret_cast<HashSet140AB99C0*>(reinterpret_cast<char*>(parent)+0x48),reinterpret_cast<Key140AB99C0*>(reinterpret_cast<char*>(output)+0x24)):false;// non-original: compiler publication boundary preserves observed output store before register restoration.
output->selected=selected; _ReadWriteBarrier();return success;}



