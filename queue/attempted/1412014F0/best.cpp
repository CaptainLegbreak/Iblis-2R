struct Unknown_14074CA20{void* data;unsigned long long size;};
int sub_0000000140A6CFB0(Unknown_14074CA20**); // 0x0000000140A6CFB0
int sub_0000000140A6BCC0(unsigned long long); // 0x0000000140A6BCC0
struct Message{void* vtable;Unknown_14074CA20* unknown;unsigned flags;int cached;Message* first;Message* second;unsigned long long third;};
int sub_000000014118E530(const Message*); // 0x000000014118E530
extern Message* g_0000000141E0FE18; // 0x0000000141E0FE18
// Inferred generated-size method with two nested-message defaults and one uint64 field; no unproved library clobber model.
// 0x00000001412014F0
int sub_00000001412014F0(Message* self){int total=0;if((unsigned char)self->flags){auto defaults=g_0000000141E0FE18;if(self->flags&1)total=sub_000000014118E530(self->first?self->first:defaults->first)+1;if((unsigned char)(self->flags>>1)&1)total+=sub_000000014118E530(self->second?self->second:defaults->second)+1;if((unsigned char)(self->flags>>2)&1)total+=sub_0000000140A6BCC0(self->third)+1;}if(self->unknown&&self->unknown->size)total+=sub_0000000140A6CFB0(&self->unknown);self->cached=total;return total;}
