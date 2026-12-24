struct Matrix_140E7AD40{float m[9];};
void sub_0000000140E7C0D0(Matrix_140E7AD40*,float*); // 0x0000000140E7C0D0
// Inferred magnitude helper followed by determinant sign correction; native unordered comparison also takes the negate arm.
// 0x0000000140E7AD40
float* sub_0000000140E7AD40(Matrix_140E7AD40* matrix,float* output){sub_0000000140E7C0D0(matrix,output);auto m=matrix->m;float a=(m[5]*m[6]-m[3]*m[8])*m[1];float b=(m[4]*m[8]-m[7]*m[5])*m[0];float c=(m[7]*m[3]-m[4]*m[6])*m[2];float determinant=(a+b)+c;if(!(determinant>=0.f))*output=-*output;return output;}
