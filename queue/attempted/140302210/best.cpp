using U64=unsigned long long;
struct Seed{unsigned low,high;};struct Level{char prefix[0x1E4];Seed seed;};
struct Entry{int preset,picked,x,y;};typedef Entry CliffRow[5];
void sub_00000001402F3BA0(unsigned char,Level*,int,int,int,int,bool); // 0x1402F3BA0
extern const CliffRow g_0000000141730D00[8]={    { { 376, 1, 0, 4 }, { 378, -1, 2, 4 }, { 377, -1, 4, 4 }, { 377, -1, 6, 4 }, { 376, 2, 8, 4 } },
    { { 376, 1, 0, 4 }, { 377, -1, 2, 4 }, { 378, -1, 4, 4 }, { 377, -1, 6, 4 }, { 376, 2, 8, 4 } },
    { { 376, 1, 0, 4 }, { 377, -1, 2, 4 }, { 377, -1, 4, 4 }, { 378, -1, 6, 4 }, { 376, 2, 8, 4 } },
    { { 376, 2, 8, 4 }, { 377, -1, 6, 4 }, { 382, -1, 4, 4 }, { 381, -1, 4, 6 }, { 379, 2, 4, 8 } },
    { { 376, 2, 8, 4 }, { 378, -1, 6, 4 }, { 382, -1, 4, 4 }, { 380, -1, 4, 6 }, { 379, 2, 4, 8 } },
    { { 379, 1, 4, 0 }, { 381, -1, 4, 2 }, { 380, -1, 4, 4 }, { 380, -1, 4, 6 }, { 379, 2, 4, 8 } },
    { { 379, 1, 4, 0 }, { 380, -1, 4, 2 }, { 381, -1, 4, 4 }, { 380, -1, 4, 6 }, { 379, 2, 4, 8 } },
    { { 379, 1, 4, 0 }, { 380, -1, 4, 2 }, { 380, -1, 4, 4 }, { 381, -1, 4, 6 }, { 379, 2, 4, 8 } }}; // 0x141730D00
inline unsigned Roll(Seed*s){U64 value=U64(s->low)*0x6AC690C5+s->high;s->low=unsigned(value);s->high=unsigned(value>>32);return unsigned(value);}
// Literal primary OutDesr204 last-field cursor. Integer address cursor is a labelled
// representation of the same actual member addresses, so final loop increment does
// not form an out-of-range pointer. Every dereference is a real aligned Entry.
// 0x140302210
void sub_0000000140302210(unsigned char version,Level*level){unsigned row=Roll(&level->seed)&7;U64 yAddress=reinterpret_cast<U64>(&g_0000000141730D00[row][0].y);for(int i=0;i<5;++i,yAddress+=sizeof(Entry)){const Entry*e=reinterpret_cast<const Entry*>(yAddress-12);sub_00000001402F3BA0(version,level,e->x,e->y,e->preset,e->picked,false);}}
