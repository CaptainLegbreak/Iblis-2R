extern "C" int abs(int);
#pragma intrinsic(abs)
struct sub_0000000141003B10_Row{int nValue,nUnused04,nUnused08;};
extern sub_0000000141003B10_Row g_0000000141D26A50[]; // 0x0000000141D26A50
struct Vector_F08940{int values[3];int&operator[](unsigned long long index){return values[index];}};
struct Sign_F08940{signed char x,y;};struct Permutation_F08940{unsigned char x,y;};
// Inferred orientation conversion: the fast table fixes axis one and permutes/signs axes two/three. These are semantic direction/sign pairs, not machine-code bytes. Slow table is mutable runtime state (zero in the original dump).
// 0x0000000140F08940
Vector_F08940*sub_0000000140F08940(Vector_F08940*out,int from,int to,bool absolute){
 static const Sign_F08940 signs[16]={{1,1},{-1,1},{1,-1},{1,1},{1,-1},{1,1},{1,1},{-1,1},{1,-1},{1,1},{1,1},{-1,1},{1,1},{-1,1},{1,-1},{1,1}};
 static const Permutation_F08940 permutations[16]={{1,2},{2,1},{1,2},{2,1},{2,1},{1,2},{2,1},{1,2},{1,2},{2,1},{1,2},{2,1},{2,1},{1,2},{2,1},{1,2}};
 if(from<4&&to<4){int index=from*4+to;const auto&sign=signs[index];const auto&permutation=permutations[index];int z=(permutation.y+1)*sign.y;int y=(permutation.x+1)*sign.x;out->values[0]=1;out->values[2]=z;out->values[1]=y;}
 else{const auto&source=g_0000000141D26A50[from];const auto&target=g_0000000141D26A50[to];unsigned long long x=(unsigned)(abs(target.nValue)-1),y=(unsigned)(abs(target.nUnused04)-1),z=(unsigned)(abs(target.nUnused08)-1);Vector_F08940 result;if(absolute){result[x]=abs(source.nValue);result[y]=abs(source.nUnused04);result[z]=abs(source.nUnused08);}else{result[x]=(target.nValue<0?-1:1)*source.nValue;result[y]=(target.nUnused04<0?-1:1)*source.nUnused04;result[z]=(target.nUnused08<0?-1:1)*source.nUnused08;}*out=result;}
 return out;
}



