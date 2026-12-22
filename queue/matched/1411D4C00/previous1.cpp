struct IAllocator_415AEB00{virtual void S0();virtual void S1();virtual void S2();virtual void S3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct IAllocator{virtual void S0();virtual void*Allocate(unsigned long long,unsigned long long);virtual void S2();virtual void S3();virtual void Free(void*);};
struct DefaultAllocator{const void*pVtbl;};
extern DefaultAllocator g_0000000141F2E6B8; // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780; // 0x0000000141F2E780
extern const char g_0000000141788AB8[]; // 0x0000000141788AB8
extern void* g_00000001417D4D30[]; // 0x00000001417D4D30
extern const char g_000000014176C5F0[]; // 0x000000014176C5F0
struct ProtoString_1413B9650{char*pData;unsigned long long nSize;long long nCapacity;};
extern ProtoString_1413B9650* g_0000000141DEAF58; // 0x0000000141DEAF58
inline IAllocator* GetAllocator(){auto p=g_0000000141F2E780;if(!p){g_0000000141F2E6B8.pVtbl=g_0000000141788AB8;p=reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);g_0000000141F2E780=p;}return p;}
struct Array_140724520;
void sub_0000000140724520(Array_140724520*); // 0x0000000140724520
void sub_0000000140A7CCF0(void*); // 0x0000000140A7CCF0
struct Owner_1411D4C00{const void*vptr;void*unknown;unsigned long long gap10,gap18;ProtoString_1413B9650*text;unsigned long long gap28;char member30;~Owner_1411D4C00();};
// non-original: vtable publication in both ownership cases preserves actual compare-before-publication order; compiler may merge it.
// Inferred message destruction view; actual member destructor addresses and both vtable publications retained.
// 0x00000001411D4C00
Owner_1411D4C00::~Owner_1411D4C00(){auto self=this;auto text=self->text;if(text!=g_0000000141DEAF58){self->vptr=g_00000001417D4D30;if(text){if(text->nCapacity>=0){auto data=text->pData;sub_0000000140BB4BD0()->Free(data);}GetAllocator()->Free(text);}}else{self->vptr=g_00000001417D4D30;}sub_0000000140724520(reinterpret_cast<Array_140724520*>(&self->member30));sub_0000000140A7CCF0(&self->unknown);self->vptr=g_000000014176C5F0;}






