struct Unknown_14074CA20{char prefix[8];unsigned long long count;};
int Size(Unknown_14074CA20**); // 0x0000000140A6CFB0
struct Message{void*vptr;Unknown_14074CA20*unknown;unsigned flags,cached;};
// 0x000000014117A5C0
unsigned sub_000000014117A5C0(Message*self){unsigned total=0,flags=self->flags;if(static_cast<unsigned char>(flags)){
if(static_cast<unsigned char>(flags>>0)&1)total+=2;
if(static_cast<unsigned char>(flags>>1)&1)total+=2;
if(static_cast<unsigned char>(flags>>2)&1)total+=2;
if(static_cast<unsigned char>(flags>>3)&1)total+=2;
if(static_cast<unsigned char>(flags>>4)&1)total+=2;
if(static_cast<unsigned char>(flags>>5)&1)total+=2;
if(static_cast<unsigned char>(flags>>6)&1)total+=2;
if(static_cast<unsigned char>(flags>>7)&1)total+=2;
}if(self->unknown&&self->unknown->count)total+=Size(&self->unknown);self->cached=total;return total;}
