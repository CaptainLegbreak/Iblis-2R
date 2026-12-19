

struct Cell{unsigned value,pad;};struct CellArray{Cell* data;int* rows;Cell& At(int x,int y){return data[static_cast<long long>(rows[y])+x];}};
struct Grid{char prefix[0x20];CellArray tiles;char gap30[0x40];CellArray flags;};
struct Owner1402F38F0{char prefix[0x18];Grid* grid;};
void sub_00000001402F3BA0(unsigned char,Owner1402F38F0*,int,int,int,int,bool); // 0x00000001402F3BA0
// iblis: differs this caller sets seven physical arguments: versionCL,ownerRDX,xR8D,yR9D,code,-1,false; older3argument declarations omit observed setup and use ownerRCX incorrectly for this call.
// non-original: selected DWORD cell read retains observed register materialization before64-bit bit extraction.
// non-original:64-bit word view of the DWORD-derived cell bit9 preserves the observed predicate.
static inline unsigned long long HasBit_303DB0(unsigned long long value,unsigned bit){return (value>>bit)&1;}
// 0x0000000140303DB0
int sub_0000000140303DB0(unsigned char version,Owner1402F38F0* self,int x,int y){auto grid=self->grid;__int64 flags=*static_cast<const volatile unsigned*>(&grid->flags.At(x,y).value);if(HasBit_303DB0(flags,9)){unsigned id=grid->tiles.At(x,y).value;if(id-0x393<=7){sub_00000001402F3BA0(version,self,x,y,id+0x10,-1,false);return 1;}}return 0;}






// non-original: ordinary scalar-return bit-extraction helper preserves the full-width intermediate; no extra reads, fake uses or fields.
