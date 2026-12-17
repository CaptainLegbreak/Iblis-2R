struct Child;struct Other;
struct Unknown_14074CA20{void* data;unsigned long long size;};
int sub_0000000140A6CFB0(Unknown_14074CA20**);
int sub_000000014118E530(Child*); // 0x000000014118E530
int sub_000000014125D120(Other*); // 0x000000014125D120
struct Message_1411E8820;
extern Message_1411E8820* g_0000000141E0FD88; // 0x0000000141E10180
struct Message{void* vptr;Unknown_14074CA20* unknown;unsigned flags,cached;Child* first;Child* second;Other* third;};
inline bool Has(unsigned flags,unsigned bit){return (static_cast<unsigned char>(flags>>bit)&1)!=0;}
// non-original: physical default-record view documents observed three pointer fields despite canonical forward-only global message identity.
// 0x000000014125C7E0
int sub_000000014125C7E0(Message* self){unsigned total=0;unsigned flags=self->flags;if(static_cast<unsigned char>(flags)){auto defaults=reinterpret_cast<Message*>(g_0000000141E0FD88);if(Has(flags,0)){auto p=self->first;if(!p)p=defaults->first;total+=1+sub_000000014118E530(p);flags=self->flags;}if(Has(flags,1)){auto p=self->second;if(!p)p=defaults->second;total+=1+sub_000000014118E530(p);flags=self->flags;}if(Has(flags,2)){auto p=self->third;if(!p)p=defaults->third;total+=1+sub_000000014125D120(p);}}if(self->unknown&&self->unknown->size)total+=sub_0000000140A6CFB0(&self->unknown);self->cached=total;return static_cast<int>(total);}
