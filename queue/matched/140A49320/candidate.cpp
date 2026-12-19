struct Identity_A49320{virtual void Slot0();virtual void Slot1();virtual void AddRef();};
struct Resource_A49320{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Slot4();virtual void Slot5();virtual void Slot6();virtual void GetIdentity(Identity_A49320**);};
struct Descriptor_A49320{Resource_A49320*resource;unsigned int hash;unsigned int format:4;unsigned int formatCopy:4;unsigned int first:11;unsigned int last:11;unsigned int reserved:2;};
// Non-original inferred pointer identity/hash and packed resource-view descriptor.
// 0x0000000140A49320
void sub_0000000140A49320(Descriptor_A49320*p,Resource_A49320*resource,unsigned int format,unsigned int unused,unsigned int first,unsigned int count){Identity_A49320*identity=nullptr;if(resource){resource->GetIdentity(&identity);identity->AddRef();}p->resource=resource;unsigned long long hash=(unsigned long long)identity;hash^=hash>>33;hash*=0xff51afd7ed558ccdull;hash^=hash>>33;hash*=0xc4ceb9fe1a85ec53ull;hash^=hash>>33;p->hash=(unsigned int)hash;p->format=format;p->formatCopy=format;p->first=first;p->last=first+count-1;p->reserved=3;}
