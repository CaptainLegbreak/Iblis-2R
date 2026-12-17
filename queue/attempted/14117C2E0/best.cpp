struct Unknown_14074CA20{void* data;unsigned long long size;};
int sub_0000000140A6BCC0(unsigned long long);
int sub_0000000140A6CFB0(Unknown_14074CA20**);
inline unsigned Varint(unsigned v){if(v<0x80)return 1; if(v<0x4000)return 2;if(v<0x200000)return 3;return v<0x10000000?4:5;}
struct Message{void* vptr;Unknown_14074CA20* unknown;unsigned flags;unsigned cached;unsigned long long* values;int count;unsigned gap;unsigned payload;};
// Inferred packed repeated-uint64 ByteSize; external protobuf runtime helpers remain opaque, no partial body/clobber model.
// 0x000000014117C2E0
int sub_000000014117C2E0(Message* self){unsigned bytes=0;for(int i=0;i<self->count;++i)bytes+=sub_0000000140A6BCC0(self->values[i]);unsigned total=bytes;if(static_cast<int>(bytes)>0)total+=1+Varint(bytes);self->payload=bytes;if(self->unknown&&self->unknown->size)total+=sub_0000000140A6CFB0(&self->unknown);self->cached=total;return static_cast<int>(total);}

