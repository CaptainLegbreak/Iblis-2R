
## 2r-lanes0406-esk (esk), 2026-12-16 22:48:51

Buffered engine-node construction261 B. Initial standard placement form260 had missing allocation null guard and incorrect guessed parent field; corrected parent owner+8 prefix and explicit null allocation branch256. Opaque raw storage two-phase constructor recreates observed duplicate zero at+88 around derived-vtable store264; nullable custom placement266. Native nodeRBX, zeroECX; ours initial node-null produces persistent EBXzero and actualnodeR9, plus buffer pointer reload. Standard new header versus custom placement contract matters. Important: fallback7E2F70 canonical fourth Retry input is overwritten before read in verified body; candidate keeps canonical declaration and labels explicit 3-arg ABI cast corresponding to native missing R9 setup. This is a non-original LTCG ABI adaptation requiring semantic owner review if ever exact, not a new canonical prototype. Raw two-phase hierarchy is inferred, labelled, never certified as original. No source bytes/constants committed.

Compatibility provenance: mandatory guarded original-image runner SHA25688ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c, recovered pages excluded; compiler flags unchanged, no game execution.

```cpp
#include <new>
struct Retry_1407E2F70 {bool bRetry;unsigned char aPad[3];};
void* sub_00000001407E2F70(unsigned long long,unsigned,int,Retry_1407E2F70); // 0x00000001407E2F70
using Allocate_1407E9D10=void*(*)(unsigned long long,unsigned,int);
extern Allocate_1407E9D10 g_0000000141DE7268; // 0x0000000141DE7268
struct Array_1407ECDB0 {unsigned long long* pData;unsigned nCount,nCapacity;};
struct Owner_1407ECDB0 {char pad0[32];Array_1407ECDB0 tArray;};
void sub_00000001407ECDB0(Owner_1407ECDB0*,unsigned long long); // 0x00000001407ECDB0
extern const char g_00000001417320E0[]; // 0x00000001417320E0
extern const char g_0000000141755EA8[]; // 0x0000000141755EA8
struct Factory_1407E9D10 {char unknown[32];Owner_1407ECDB0* owner;};
struct Buffer_1407E9D10 {unsigned kind;unsigned long long values[9];unsigned state;unsigned long long last;void* data;unsigned long long unknown68,unknown70,inlineWords[2];Buffer_1407E9D10(){values[8]=0;data=inlineWords;inlineWords[0]=0;inlineWords[1]=0;kind=0;for(unsigned i=0;i<8;++i)values[i]=0;state=0;last=0;}};
// Non-original explicit vtable view models the observed base/derived construction sequence.
struct Node_1407E9D10 {const void* table;unsigned kind;void* payload;Buffer_1407E9D10* buffer;Owner_1407ECDB0* owner;int index;void* argument;void* parent;Buffer_1407E9D10 storage;
 Node_1407E9D10(Owner_1407ECDB0* p,void* arg,void* value):table(g_00000001417320E0),kind(7),payload(value),buffer(&storage),owner(p),index(-1),argument(arg),parent(p?*(void**)((char*)p+8):nullptr){table=g_0000000141755EA8;}
};
// Non-original call ABI adaptation omits the fallback retry input: its verified body overwrites bRetry before reading it.
// Non-original parent prefix view reads the observed owner+8 field; canonical Owner padding remains untouched.
// Allocates and registers a buffered engine node.
// 0x00000001407E9D10
Node_1407E9D10* sub_00000001407E9D10(Factory_1407E9D10* p,void* argument,void* payload){auto allocate=g_0000000141DE7268;void* memory=allocate?allocate(200,8,0):reinterpret_cast<Allocate_1407E9D10>(sub_00000001407E2F70)(200,8,0);Node_1407E9D10* node=nullptr;if(memory)node=new(memory)Node_1407E9D10(p->owner,argument,payload);sub_00000001407ECDB0(p->owner,(unsigned long long)node);return node;}

```
