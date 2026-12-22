struct Predicate{unsigned long long value;};
// noalias: the link had this function's body and knew that it changes nothing the caller reads
__declspec(noalias) bool sub_0000000140B67310(Predicate*,int,int); // 0x0000000140B67310
// iblis: differs the same object under the type this unit uses
// Non-original ternary median view, observed predicate byvalue home and cachedthirdvalue; no vendoridentity established.
// 0x0000000140B68F20
const int& sub_0000000140B68F20(const int&a,const int&b,const int&c,Predicate predicate){int third=c;if(sub_0000000140B67310(&predicate,a,b)){if(sub_0000000140B67310(&predicate,b,third))return b;if(sub_0000000140B67310(&predicate,a,third))return c;return a;}if(sub_0000000140B67310(&predicate,a,third))return a;if(sub_0000000140B67310(&predicate,b,third))return c;return b;}

