// Non-original partial item and color-override record views.
struct Data{char pad[0x18];unsigned flags;};struct Unit{int type;char p[0xc];Data* data;};struct Record{char pad[0x156];unsigned char overrideColor;};
int sub_0000000140273980(Unit*,int); // 0x0000000140273980
inline unsigned long long Flags(Unit* item,unsigned mask){if(item&&item->type==4&&item->data)return item->data->flags&mask;return 0;}
// 0x000000014021AEC0
int sub_000000014021AEC0(Unit* item,Record* record,int quality){int color=0;switch(quality){case 7:color=4;break;case 4:color=3;break;case 6:color=9;break;case 8:color=8;break;case 9:color=10;break;case 5:color=2;break;default:if(Flags(item,0x800)||Flags(item,0x400000))color=5;break;}if(Flags(item,0x100))color=1;else if(record->overrideColor)color=28;if(sub_0000000140273980(item,75))color=26;return color;}
