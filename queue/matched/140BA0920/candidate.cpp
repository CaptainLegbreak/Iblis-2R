struct IAllocator_415AEB00{virtual void S0();virtual void S1();virtual void S2();virtual void S3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
using U64=unsigned long long;
void sub_0000000140A02FE0(void*); // 0x0000000140A02FE0
extern const char g_000000014167F0C8[]; // 0x000000014167F0C8
extern void* g_00000001416E0F88[];   // 0x00000001416E0F88
struct Message;
extern Message* ChannelId_default_instance_; // 0x0000000141D207F0
struct Owned{virtual void Destroy(int);};
struct Value{const void*vptr;char member[16];Owned*owned;U64 words[2];void*data;U64 count;long long capacity;void Destroy(){if(capacity>=0){auto storage=data;sub_0000000140B3AC60()->Free(storage);}if(reinterpret_cast<void*>(this)!=ChannelId_default_instance_){vptr=(const char*)g_00000001416E0F88;if(owned)owned->Destroy(1);}else vptr=(const char*)g_00000001416E0F88;sub_0000000140A02FE0(member);vptr=g_000000014167F0C8;}};
struct Record{U64 prefix[2];Value value;};struct Iterator{Record*data;U64 index;};
// non-original: vtable publication is duplicated across the real default-instance branch, following verified generated-message destructor shape15C6A0.
// non-original: explicit observed vtable phase model; physical iterator values and 88-byte records preserved.
// 0x0000000140BA0920
void sub_0000000140BA0920(void*,const Iterator*first,const Iterator*last){auto end=*last;alignas(16) auto cursor=*first;while(cursor.index!=end.index){cursor.data[cursor.index].value.Destroy();++cursor.index;if(cursor.index==21)cursor.index=0;}}
