#include <intrin.h>
// Actual complete verified TimeUnit mapping body, kept private/noinline to expose its genuinely unused RCX input without inventing clobbers.
void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
static __declspec(noinline) int sub_0000000140D59830(void*,int);
// 0x0000000140D59830
static int sub_0000000140D59830(void* pUnused, int nTimeUnit)
{
    switch (nTimeUnit)
    {
    case 0:
        break;
    case 1:
        return 2;
    case 2:
        return 4;
    default:
        sub_0000000140BD1C10("SoundEngine", 4, "<>", 0, "%s %s", "INTERNAL", "Attempted to get invalid TimeUnit!");
        break;
    }
    return 1;
}

struct State{void*prefix;unsigned count;};struct Backend{void**table;char gap8[0x1B8];unsigned kind;};
struct Resource{char gap[0x10];Backend*backend;};struct Node{void*prefix;State*state;void*active;void*unused;Resource*resource;};
// non-original: snapshot publication boundary retains actual emptiness materialization before reloading the owner handle.
inline unsigned char Empty(State*state){unsigned char result=1;if(state)result=state->count==0;_ReadWriteBarrier();return result;}
// non-original: ordinary result-bearing backend accessor retains actual error54 and virtual slotC0, without guessing unrelated interface entries.
inline int ReadPosition(Backend*self,void*out,int unit){if(self->kind!=0&&self->kind!=7)return 54;using Fn=int(*)(Backend*,void*,int);return reinterpret_cast<Fn>(self->table[0x18])(self,out,unit);}
// 0x0000000140D5C1B0
bool sub_0000000140D5C1B0(void*unused,Node**handle,void*out,int unit){if(!*handle||Empty((*handle)->state)||!(*handle)->active)return false;auto backend=(*handle)->resource->backend;if(!backend)return false;int mapped=sub_0000000140D59830(nullptr,unit);return ReadPosition(backend,out,mapped)==0;}






