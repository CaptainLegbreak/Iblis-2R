struct Unknown_141228320{char prefix[8];unsigned long long count;};
int Size(Unknown_141228320**); // 0x0000000140A6CFB0
struct Text_141228320{char prefix[8];unsigned size;};
struct Message_141228320{void* vptr;Unknown_141228320* unknown;unsigned flags;unsigned cached;float a;float b;Text_141228320* first;Text_141228320* second;};
inline unsigned Varint(unsigned n){if(n<0x80)return 1;if(n<0x4000)return 2;if(n<0x200000)return 3;return n<0x10000000?4:5;}
// 0x0000000141228320
unsigned sub_0000000141228320(Message_141228320* self)
{
    unsigned total=0;
    unsigned flags=self->flags;
    if(static_cast<unsigned char>(flags))
    {
        if(flags&1) total=5;
        if((flags>>1)&1) total+=5;
        if((flags>>2)&1){unsigned n=self->first->size;total+=1+Varint(n)+n;}
        if((flags>>3)&1){unsigned n=self->second->size;total+=1+Varint(n)+n;}
    }
    if(self->unknown&&self->unknown->count) total+=Size(&self->unknown);
    self->cached=total;
    return total+Varint(total);
}
