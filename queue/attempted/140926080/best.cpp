#include <cstring>
#include <initializer_list>
#include <cmath>
#include <algorithm>
union Point{struct{int x,y;};unsigned char representation[8];Point(const Point&other){memcpy(representation,other.representation,8);}};struct Dims{union{int value[3];unsigned char representation[12];};Dims(int x,int y,int z):value{x,y,z}{}Dims(const Dims&other){memcpy(representation,other.representation,12);}};struct Owner_140926080{Dims Get(const Point&,const float&);};
// Inferred member dimensions result with real three-component array, round-to-nearest then quarter-size and min1.
// 0x0000000140926080
Dims Owner_140926080::Get(const Point&point,const float&scale){auto packed=point;float factor=scale;int x=(int)(long long)roundf(packed.x*factor)>>2;int y=(int)(long long)roundf(packed.y*factor)>>2;Dims result(std::max(1,x),std::max(1,y),1);return static_cast<const Dims&>(result);}



