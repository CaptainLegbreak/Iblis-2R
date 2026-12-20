struct Unknown_14074CA20{char prefix[8];unsigned long long count;};
int Size(Unknown_14074CA20**); // 0x0000000140A6CFB0
unsigned VarintSize64(unsigned long long); // 0x0000000140A6BCC0
struct Message_141185030{void* vptr;Unknown_14074CA20* unknown;unsigned flags,cached;unsigned first,second;unsigned long long third;};
inline unsigned Varint(unsigned n){if(n<0x80)return 1;if(n<0x4000)return 2;if(n<0x200000)return 3;return n<0x10000000?4:5;}
// Protobuf ByteSizeLong for a message with two 32-bit varints and one 64-bit varint.
// 0x0000000141185030
unsigned sub_0000000141185030(Message_141185030* self){unsigned total=0;unsigned flags=self->flags;if(static_cast<unsigned char>(flags)){if(flags&1)total+=1+Varint(self->first);if(static_cast<unsigned char>(flags>>1)&1)total+=1+Varint(self->second);if(static_cast<unsigned char>(flags>>2)&1)total+=1+VarintSize64(self->third);}if(self->unknown&&self->unknown->count)total+=Size(&self->unknown);self->cached=total;return total;}
