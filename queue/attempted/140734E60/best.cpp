// Computes the serialized size of a message with optional varint, string and flag fields and three repeated varint lists, caching it.
struct Unknown_140734E60{void* p0;unsigned long long count;};
int Size(Unknown_140734E60**); // 0x0000000140A6CFB0
struct Text_140734E60{void* data;unsigned size;};
struct RepeatedInt_140734E60{int* data;int count;int capacity;};
struct RepeatedUInt_140734E60{unsigned* data;int count;int capacity;};
struct Message_140734E60{
 void* vtbl;                       // 0x00
 Unknown_140734E60* unknown;       // 0x08
 unsigned flags;                   // 0x10
 int cached;                       // 0x14
 int f18;int f1c;                  // 0x18
 RepeatedInt_140734E60 list20;     // 0x20
 int f30;unsigned f34;             // 0x30
 Text_140734E60* text;             // 0x38
 unsigned f40;unsigned f44;        // 0x40
 RepeatedUInt_140734E60 list48;    // 0x48
 RepeatedUInt_140734E60 list58;    // 0x58
 unsigned f68;char b6c[4];         // 0x68
 int f70;char b74[4];              // 0x70
 int f78;int f7c;int f80;unsigned f84; // 0x78
 unsigned f88;int f8c;int f90;     // 0x88
};
inline int Varint(unsigned n){if(n<0x80)return 1;if(n<0x4000)return 2;if(n<0x200000)return 3;return n<0x10000000?4:5;}
inline int Int32Size(int n){if(n<0)return 10;return Varint(n);}
// 0x0000000140734E60
int sub_0000000140734E60(Message_140734E60* self){
 int total=0;
 unsigned flags=self->flags;
 if(static_cast<unsigned char>(flags)){
  if(flags&1)total+=1+Int32Size(self->f18);
  if(static_cast<unsigned char>(flags>>1)&1)total+=1+Int32Size(self->f1c);
  if(static_cast<unsigned char>(flags>>3)&1)total+=1+Int32Size(self->f30);
  if(static_cast<unsigned char>(flags>>4)&1)total+=1+Varint(self->f34);
  if(static_cast<unsigned char>(flags>>5)&1){unsigned n=self->text->size;total+=1+(Varint(n)+n);}
  if(static_cast<unsigned char>(flags>>6)&1)total+=1+Varint(self->f40);
  if(static_cast<unsigned char>(flags>>7)&1)total+=1+Varint(self->f44);
 }
 if(flags&0xff00){
  if(static_cast<unsigned char>(flags>>8)&1)total+=1+Varint(self->f68);
  if(static_cast<unsigned char>(flags>>11)&1)total+=1+1;
  if(static_cast<unsigned char>(flags>>12)&1)total+=1+1;
  if(static_cast<unsigned char>(flags>>13)&1)total+=1+1;
  if(static_cast<unsigned char>(flags>>14)&1)total+=1+1;
  if(static_cast<unsigned char>(flags>>15)&1)total+=2+1;
 }
 if(flags&0xff0000){
  if(static_cast<unsigned char>(flags>>16)&1)total+=2+Int32Size(self->f70);
  if(static_cast<unsigned char>(flags>>17)&1)total+=2+1;
  if(static_cast<unsigned char>(flags>>18)&1)total+=2+1;
  if(static_cast<unsigned char>(flags>>19)&1)total+=2+1;
  if(static_cast<unsigned char>(flags>>20)&1)total+=2+Int32Size(self->f78);
  if(static_cast<unsigned char>(flags>>21)&1)total+=2+Int32Size(self->f7c);
  if(static_cast<unsigned char>(flags>>22)&1)total+=2+Int32Size(self->f80);
  if(static_cast<unsigned char>(flags>>23)&1)total+=2+Varint(self->f84);
 }
 if(flags&0xff000000){
  if(static_cast<unsigned char>(flags>>24)&1)total+=2+Varint(self->f88);
  if(static_cast<unsigned char>(flags>>25)&1)total+=2+Int32Size(self->f8c);
  if(static_cast<unsigned char>(flags>>26)&1)total+=2+Int32Size(self->f90);
 }
 {int size=0;for(int i=0;i<self->list20.count;++i)size+=Int32Size(self->list20.data[i]);total+=1*self->list20.count+size;}
 {int size=0;for(int i=0;i<self->list48.count;++i)size+=Varint(self->list48.data[i]);total+=1*self->list48.count+size;}
 {int size=0;for(int i=0;i<self->list58.count;++i)size+=Varint(self->list58.data[i]);total+=1*self->list58.count+size;}
 if(self->unknown&&self->unknown->count)total+=Size(&self->unknown);
 self->cached=total;
 return total;
}
