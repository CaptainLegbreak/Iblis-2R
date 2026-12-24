struct IAllocator_415AEB00{virtual void S0();virtual void S1();virtual void S2();virtual void S3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct IAllocator{virtual void S0();virtual void*Allocate(unsigned long long,unsigned long long);virtual void S2();virtual void S3();virtual void Free(void*);};
struct DefaultAllocator{const void*pVtbl;};
extern DefaultAllocator g_DefaultAllocator; // 0x0000000141E3F448
extern IAllocator* g_pAllocator; // 0x0000000141E3F510
extern const char g_000000014169B820[]; // 0x000000014169B820
extern void* g_00000001416E7928[]; // 0x00000001416E7928
extern const char g_000000014167F0C8[]; // 0x000000014167F0C8
struct ProtoString_14132B2C0{char*pData;unsigned long long nSize;long long nCapacity;};
extern ProtoString_14132B2C0* g_0000000141CFBD30; // 0x0000000141CFBD30
inline IAllocator* GetAllocator(){auto p=g_pAllocator;if(!p){g_DefaultAllocator.pVtbl=g_000000014169B820;p=reinterpret_cast<IAllocator*>(&g_DefaultAllocator);g_pAllocator=p;}return p;}
struct Array_1406B4820;
void sub_00000001406B4820(Array_1406B4820*); // 0x00000001406B4820
void sub_0000000140A02FE0(void*); // 0x0000000140A02FE0
struct Owner_141150430{const void*vptr;void*unknown;unsigned long long gap10,gap18;ProtoString_14132B2C0*text;unsigned long long gap28;char member30;~Owner_141150430();};
// non-original: vtable publication in both ownership cases preserves actual compare-before-publication order; compiler may merge it.
// Inferred message destruction view; actual member destructor addresses and both vtable publications retained.
// 0x0000000141150430
Owner_141150430::~Owner_141150430(){auto self=this;auto text=self->text;if(text!=g_0000000141CFBD30){self->vptr=g_00000001416E7928;if(text){if(text->nCapacity>=0){auto data=text->pData;sub_0000000140B3AC60()->Free(data);}GetAllocator()->Free(text);}}else{self->vptr=g_00000001416E7928;}sub_00000001406B4820(reinterpret_cast<Array_1406B4820*>(&self->member30));sub_0000000140A02FE0(&self->unknown);self->vptr=g_000000014167F0C8;}






