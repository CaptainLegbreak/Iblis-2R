// Full Maze.cpp720 antecedent; current caller establishes Level*, count order.
struct Node_1402808F0;
struct Room {Node_1402808F0* orth;};
struct Level {char prefix[0x10];Room* first;};
Room* sub_00000001402A82C0(Room*,int,int); // 0x00000001402A82C0
struct Self_1402A7E20;
Self_1402A7E20* sub_00000001402A7E20(Self_1402A7E20* pSelf);   // 0x00000001402A7E20
void sub_00000001402808F0(Node_1402808F0**,char*,int); // 0x00000001402808F0
inline Room* Adjacent(Room*r,int merge,int direction){Room*n=sub_00000001402A82C0(r,direction,merge);if(n){if(merge)((Room*)sub_00000001402A7E20((Self_1402A7E20*)r));((Room*)sub_00000001402A7E20((Self_1402A7E20*)n));}return n;}
inline void Link(Room*a,Room*b,int direction){sub_00000001402808F0(&a->orth,reinterpret_cast<char*>(b),direction);sub_00000001402808F0(&b->orth,reinterpret_cast<char*>(a),(direction-2)&3);}
// 0x00000001402A8390
void sub_00000001402A8390(Level*level,int rooms){Room*first=level->first;Room*r=first;
{const int count=rooms-1;if(count>0){
unsigned long long i=static_cast<unsigned>(count);do{r=Adjacent(r,1,1);}while(--i);
i=static_cast<unsigned>(count);do{r=Adjacent(r,1,0);}while(--i);
i=static_cast<unsigned>(count);do{r=Adjacent(r,1,3);}while(--i);}}{const int count=rooms-2;if(count>0){unsigned long long i=static_cast<unsigned>(count);do{r=Adjacent(r,1,2);}while(--i);}}
Link(r,first,2);((Room*)sub_00000001402A7E20((Self_1402A7E20*)r));((Room*)sub_00000001402A7E20((Self_1402A7E20*)first));}



