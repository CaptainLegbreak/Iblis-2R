struct Unknown;
unsigned sub_0000000140A6BCC0(unsigned long long);
unsigned sub_0000000140A6CFB0(Unknown**);
struct Unknown{char prefix[8];unsigned long long count;};
struct Message{void* vptr;Unknown* unknown;unsigned has;unsigned cached;unsigned long long number;};
inline unsigned Varint(unsigned n){if(n<0x80)return 1;if(n<0x4000)return 2;if(n<0x200000)return 3;return n<0x10000000?4:5;}
// 0x0000000141191810
unsigned sub_0000000141191810(Message* self){unsigned total=0;unsigned flags=self->has;if(static_cast<unsigned char>(flags)){total=2*(flags&1);if((flags>>1)&1)total+=1+sub_0000000140A6BCC0(self->number);}if(self->unknown&&self->unknown->count)total+=sub_0000000140A6CFB0(&self->unknown);self->cached=total;return total+Varint(total);}
