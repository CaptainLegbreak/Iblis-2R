struct Unknown_14075AC60{char prefix[8];unsigned long long count;};
int Size(Unknown_14075AC60**); // 0x0000000140A6CFB0
unsigned VarintSize64(unsigned long long); // 0x0000000140A6BCC0
struct Text_14075AC60{char prefix[8];unsigned size;};
struct Message_14075AC60{void* vptr;Unknown_14075AC60* unknown;unsigned flags;unsigned cached;unsigned long long number;Text_14075AC60* text;int value;};
inline unsigned Varint(unsigned n){if(n<0x80)return 1;if(n<0x4000)return 2;if(n<0x200000)return 3;return n<0x10000000?4:5;}
inline unsigned Int32Size(int n){if(n<0)return 10;return Varint((unsigned)n);}
// 0x000000014075AC60
unsigned sub_000000014075AC60(Message_14075AC60* self)
{
    unsigned total=0;
    unsigned flags=self->flags;
    if(static_cast<unsigned char>(flags))
    {
        if(flags&1) total=1+Int32Size(self->value);
        if((flags>>1)&1) total+=1+VarintSize64(self->number);
        if((flags>>2)&1){unsigned n=self->text->size;total+=1+Varint(n)+n;}
    }
    if(self->unknown&&self->unknown->count) total+=Size(&self->unknown);
    self->cached=total;
    return total+Varint(total);
}
