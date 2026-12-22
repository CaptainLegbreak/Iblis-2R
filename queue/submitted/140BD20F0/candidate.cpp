extern unsigned g_00000001416AC370[16]; // 0x00000001416AC370
// Blizzard seed/hash algorithm; actual table and case/path-normalization retained. No original source identity asserted.
static inline void Step_BD20F0(unsigned value,unsigned&hash,unsigned&seed){unsigned digit=g_00000001416AC370[value>>4]-g_00000001416AC370[value&15];hash=digit^(seed+hash);unsigned carried=seed*33+value;seed=hash+3+carried;}
// 0x0000000140BD20F0
unsigned sub_0000000140BD20F0(const unsigned char*text,unsigned char flags){unsigned hash=0x7fed7fed,seed=0xeeeeeeee;unsigned ch=*text++;if(flags&1){for(;ch;ch=*text++){Step_BD20F0(ch,hash,seed);}return hash?hash:1;}else{for(;ch;ch=*text++){unsigned value=ch;if(value-'a'<=25)value-=32;if(value=='/')value='\\';Step_BD20F0(value,hash,seed);}}return hash?hash:1;}
