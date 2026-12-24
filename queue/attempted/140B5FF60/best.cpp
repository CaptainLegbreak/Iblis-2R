extern "C" void* memcpy(void*,const void*,unsigned long long);
unsigned sub_0000000140B616E0(unsigned,const void*,unsigned); // 0x0000000140B616E0
unsigned sub_0000000140B5D0B0(unsigned,const void*,unsigned long long); // 0x0000000140B5D0B0
struct Format{char gap[0x2c];int checksumKind;};struct Stream{char*data;unsigned available,total;char gap10[0x18];Format*format;char gap30[0x1c];unsigned checksum;unsigned Read(void*,unsigned);};
template<class T> inline const T& Min(const T&a,const T&b){return b<a?b:a;}
inline unsigned Adler(unsigned seed,const void*data,unsigned long long n){if(!data)return 0;return sub_0000000140B5D0B0(seed,data,n);}
// Non-original stream names, actual bounded copy/checksum selectors and original null-adler input behavior.
// 0x0000000140B5FF60
unsigned Stream::Read(void*out,unsigned requested){auto self=this;unsigned n=Min(self->available,requested);if(!n)return 0;self->available-=n;memcpy(out,self->data,n);if(self->format->checksumKind==1)self->checksum=sub_0000000140B616E0(self->checksum,out,n);else if(self->format->checksumKind==2)self->checksum=Adler(self->checksum,out,n);self->data+=n;self->total+=n;return n;}


