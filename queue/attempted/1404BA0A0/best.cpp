struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
unsigned int sub_0000000140279320(const char*,unsigned int); // 0x0000000140279320
struct String{char*data;unsigned long long size;long long capacity;};
// Non-original lower/path-normalized hash view of owned input String; physical ignored first formal retained.
// 0x00000001404BA0A0
unsigned long long sub_00000001404BA0A0(void*,String*text){auto p=text->data;auto end=p+text->size;for(;p!=end;++p){unsigned char c=*p;unsigned char lower=static_cast<unsigned char>(c-'A')<=25?static_cast<unsigned char>(c+32):c;*p=lower=='\\'?'/':lower;}unsigned int hash=static_cast<unsigned int>(text->size);auto data=text->data;if(static_cast<unsigned char>(*data)){hash=sub_0000000140279320(data+1,(static_cast<unsigned char>(*data)^hash)*0x1000193);}unsigned long long result=hash;if(text->capacity>=0){sub_0000000140B3AC60()->Free(data);}return result;}

