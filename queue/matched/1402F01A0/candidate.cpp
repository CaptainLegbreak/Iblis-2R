// Full Maze.cpp720 antecedent; current caller establishes Level*, count order.
struct Node_1402C9DD0;
struct Room {Node_1402C9DD0* orth;};
struct Level {char prefix[0x10];Room* first;};
Room* sub_00000001402F00D0(Room*,int,int); // 0x00000001402F00D0
struct Self_1402EFC30;
Self_1402EFC30* sub_00000001402EFC30(Self_1402EFC30* pSelf);   // 0x00000001402EFC30
void sub_00000001402C9DD0(Node_1402C9DD0**,char*,int); // 0x00000001402C9DD0
inline Room* Adjacent(Room*r,int merge,int direction){Room*n=sub_00000001402F00D0(r,direction,merge);if(n){if(merge)((Room*)sub_00000001402EFC30((Self_1402EFC30*)r));((Room*)sub_00000001402EFC30((Self_1402EFC30*)n));}return n;}
inline void Link(Room*a,Room*b,int direction){sub_00000001402C9DD0(&a->orth,reinterpret_cast<char*>(b),direction);sub_00000001402C9DD0(&b->orth,reinterpret_cast<char*>(a),(direction-2)&3);}
// 0x00000001402F01A0
void sub_00000001402F01A0(Level*level,int rooms){Room*first=level->first;Room*r=first;
{const int count=rooms-1;if(count>0){
unsigned long long i=static_cast<unsigned>(count);do{r=Adjacent(r,1,1);}while(--i);
i=static_cast<unsigned>(count);do{r=Adjacent(r,1,0);}while(--i);
i=static_cast<unsigned>(count);do{r=Adjacent(r,1,3);}while(--i);}}{const int count=rooms-2;if(count>0){unsigned long long i=static_cast<unsigned>(count);do{r=Adjacent(r,1,2);}while(--i);}}
Link(r,first,2);((Room*)sub_00000001402EFC30((Self_1402EFC30*)r));((Room*)sub_00000001402EFC30((Self_1402EFC30*)first));}



