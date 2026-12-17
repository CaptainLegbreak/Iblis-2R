struct Unknown_14074CA20{char prefix[8];unsigned long long count;};
int Size(Unknown_14074CA20**); // 0x0000000140A6CFB0
unsigned VarintSize64(unsigned long long); // 0x0000000140A6BCC0
unsigned sub_0000000140AACB50(void*); // 0x0000000140AACB50
struct Text{char prefix[8];unsigned size;};
struct Message{void* vptr;char payload[40];Unknown_14074CA20* unknown;unsigned flags,cached;Text* text;unsigned long long number;};
inline unsigned Varint(unsigned n){if(n<0x80)return 1;if(n<0x4000)return 2;if(n<0x200000)return 3;return n<0x10000000?4:5;}
// 0x00000001412A5DE0
unsigned sub_00000001412A5DE0(Message* self){unsigned total=0;unsigned flags=self->flags;if(static_cast<unsigned char>(flags)){if(flags&1){unsigned n=self->text->size;total=n+1+Varint(n);}if(static_cast<unsigned char>(flags>>1)&1)total+=1+VarintSize64(self->number);}total+=sub_0000000140AACB50(self->payload);if(self->unknown&&self->unknown->count)total+=Size(&self->unknown);self->cached=total;return total;}


