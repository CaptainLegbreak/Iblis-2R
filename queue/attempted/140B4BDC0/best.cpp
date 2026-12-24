using U64=unsigned long long;
static inline bool Hex_BC6160(unsigned char c){return static_cast<unsigned char>(c-'0')<=9 || static_cast<unsigned char>(c-'a')<=5 || static_cast<unsigned char>(c-'A')<=5;}
static inline unsigned char Value_BC6160(const unsigned char&c){if(static_cast<unsigned char>(c-'0')<=9)return c;if(static_cast<unsigned char>(c-'a')<=5)return c-0x57;if(static_cast<unsigned char>(c-'A')<=5)return c-0x37;return 0;}
// non-original helper names; digit conversion intentionally retains actual digit character byte, without inventing a missing subtraction.
// 0x0000000140B4BDC0
long long sub_0000000140B4BDC0(unsigned char*dest,U64 capacity,const unsigned char*source,U64 length){if(!source||!length)return 0;U64 written=0;auto cursor=source;while(written<capacity&&static_cast<U64>(cursor-source)<length-1&&*cursor&&Hex_BC6160(cursor[0])&&Hex_BC6160(cursor[1])){auto first=Value_BC6160(cursor[0]);auto second=Value_BC6160(cursor[1]);cursor+=2;dest[written++]=static_cast<unsigned char>((first<<4)+second);}return (cursor-source)/2;}
