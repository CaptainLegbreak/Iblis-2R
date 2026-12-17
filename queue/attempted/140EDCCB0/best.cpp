#include <cstring>
#include <intrin.h>
extern "C" __declspec(dllimport) int SetEvent(void*);
struct Snapshot{char bytes[0xD8];};
struct Owner{char prefix[0xC8];void* event;};
// non-original: volatile local snapshot preserves the full observed216B copy before event publication; its class identity is unknown.
// 0x0000000140EDCCB0
int sub_0000000140EDCCB0(Owner* self,const Snapshot* input){volatile Snapshot snapshot;std::memcpy(const_cast<Snapshot*>(&snapshot),input,sizeof snapshot);_ReadWriteBarrier();return SetEvent(self->event);}
