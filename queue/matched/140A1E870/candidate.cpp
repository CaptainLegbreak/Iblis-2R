// Non-original observed packed resource descriptor fields; widths preserve exact native truncation.
struct Packed_A1E870{unsigned short width,height;unsigned int kind:4,property:8,value:11,level:4,mode:3,reserved:2;unsigned int format:5,flag0:1,flag1:1,flag2:1,reserved2:24;};
struct Input_A1E870{unsigned char kind;char pad1[3];unsigned int format;unsigned char property;char pad9[11];unsigned short width;char pad16[2];unsigned short height;char pad1A[2];unsigned int specialValue,ordinaryValue,level;unsigned char mode;char pad29[0x13];unsigned char flag0,flag1,flag2;};
// Packs the descriptor, preserving its demonstrated untouched high bits.
// 0x0000000140A1E870
void sub_0000000140A1E870(Packed_A1E870* out,const Input_A1E870* in){out->width=in->width-1;out->height=in->height-1;out->kind=in->kind;out->property=in->property;out->value=(in->kind==8?in->specialValue:in->ordinaryValue)-1;out->level=in->level-1;out->mode=in->mode;out->format=in->format;out->flag0=in->flag0;out->flag1=in->flag1;out->flag2=in->flag2;}
