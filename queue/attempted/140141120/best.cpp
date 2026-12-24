struct Path_140141120 { unsigned short zero0,x,zero4,y; char gap8[8]; unsigned staticX,staticY; };
struct Unit_140141120 { unsigned type; char gap4[0x34]; Path_140141120* path; };
inline int X_140141120(Unit_140141120* u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:return u->path?u->path->x:0;}}
inline int Y_140141120(Unit_140141120* u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:return u->path?u->path->y:0;}}
struct Comparator_140141120 {
 bool Compare(Unit_140141120*const& left,Unit_140141120*const& right) const;
};
// 0x0000000140141120
bool Comparator_140141120::Compare(Unit_140141120*const& left,Unit_140141120*const& right) const {
 unsigned leftY=Y_140141120(left);
 unsigned rightY=Y_140141120(right);
 if(leftY==rightY)return (unsigned)X_140141120(left)<(unsigned)X_140141120(right);
 return (unsigned)Y_140141120(left)<(unsigned)Y_140141120(right);
}
