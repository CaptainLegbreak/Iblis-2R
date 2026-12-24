struct Message_0000000140CF8E90{
    void MergeFrom(const Message_0000000140CF8E90& from);   // 0x0000000140CF8E90
const void*vtbl;unsigned long long f08,f10,f18,f20,f28,f30,f38;unsigned short f40;unsigned char f42;char pad43;int f44;unsigned long long f48,f50,f58,f60,f68,f70,f78,f80,f88,f90,f98;int fa0;int gap;int fa8;};
extern const char g_00000001416B9A38[]; // 0x1416B9A38
// non-original: inferred individual initialized members from copy-constructor stores.
// 0x140C1A000
Message_0000000140CF8E90*sub_0000000140C1A000(Message_0000000140CF8E90*d,const Message_0000000140CF8E90*s){d->vtbl=g_00000001416B9A38;d->f08=0;d->f10=0;d->f18=0;d->f20=0;d->f28=0;d->f30=0;d->f38=0;d->f40=0;d->f42=0;d->f48=0;d->f44=0;d->f50=0;d->f58=0;d->f60=0;d->f68=0;d->f70=0;d->f78=0;d->f80=0;d->f88=0;d->f90=0;d->f98=0;d->fa0=0;d->MergeFrom(*(const Message_0000000140CF8E90*)s);d->fa8=s->fa8;return d;}
