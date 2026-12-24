struct Entry_140AC2680{unsigned decoded,encoded;char rest[16];};
struct Object_140AC2680{char unknown[16];Entry_140AC2680* entries;unsigned count;};
struct Range_140AC2680{unsigned start,length;};
// Inferred mapping of an encoded byte range to complete decoded blocks; status3 means unmatched bounds.
// 0x0000000140AC2680
unsigned char sub_0000000140AC2680(Object_140AC2680* self,const Range_140AC2680* request,Range_140AC2680* output){unsigned first=request->start;unsigned last=first+request->length;unsigned decoded=0;bool found=false;unsigned offset=self->count*24+12;for(unsigned i=0;i<self->count;++i){auto entry=self->entries+i;if(!found){if(offset!=first)goto next;found=true;output->start=decoded;}if(offset+entry->encoded==last){output->length=entry->decoded-output->start+decoded;return 0;}next:offset+=entry->encoded;decoded+=entry->decoded;}return 3;}
