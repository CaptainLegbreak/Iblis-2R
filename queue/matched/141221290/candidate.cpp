struct Unknown_1406DCD20{char prefix[8];unsigned long long count;};
int Size(Unknown_1406DCD20**); // 0x00000001409F32A0
unsigned VarintSize64(unsigned long long); // 0x00000001409F1FB0
unsigned ByteSize(void*); // 0x0000000140A32D00
struct Text{char prefix[8];unsigned size;};
struct Message{void* vptr;char payload[40];Unknown_1406DCD20* unknown;unsigned flags,cached;Text* text;unsigned long long number;};
inline unsigned Varint(unsigned n){if(n<0x80)return 1;if(n<0x4000)return 2;if(n<0x200000)return 3;return n<0x10000000?4:5;}
// 0x0000000141221290
unsigned sub_0000000141221290(Message* self){unsigned total=0;unsigned flags=self->flags;if(static_cast<unsigned char>(flags)){if(flags&1){unsigned n=self->text->size;total=n+1+Varint(n);}if(static_cast<unsigned char>(flags>>1)&1)total+=1+VarintSize64(self->number);}total+=ByteSize(self->payload);if(self->unknown&&self->unknown->count)total+=Size(&self->unknown);self->cached=total;return total;}


