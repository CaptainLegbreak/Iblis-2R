struct Path_14016F830 { unsigned short zero0,x,zero4,y; char gap8[8]; unsigned staticX,staticY; };
struct Unit_14016F830 { unsigned type; char gap4[0x34]; Path_14016F830* path; };
inline int X_14016F830(Unit_14016F830* u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:return u->path?u->path->x:0;}}
inline int Y_14016F830(Unit_14016F830* u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:return u->path?u->path->y:0;}}
struct Comparator_14016F830 {
 bool Compare(Unit_14016F830*const& left,Unit_14016F830*const& right) const;
};
// 0x000000014016F830
bool Comparator_14016F830::Compare(Unit_14016F830*const& left,Unit_14016F830*const& right) const {
 unsigned leftY=Y_14016F830(left);
 unsigned rightY=Y_14016F830(right);
 if(leftY==rightY)return (unsigned)X_14016F830(left)<(unsigned)X_14016F830(right);
 return (unsigned)Y_14016F830(left)<(unsigned)Y_14016F830(right);
}
