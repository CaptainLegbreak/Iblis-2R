template<class T,unsigned long long N>struct InlineArray_140815C10 {T* pData;unsigned long long nCount,nCapacity;T a[N];InlineArray_140815C10():pData(a),nCount(0),nCapacity((1ull<<63)|N){} };
struct Object_140815C10 {char unk0[0x10];bool b10;unsigned long long n18;InlineArray_140815C10<unsigned long long,4> t20;int n58;InlineArray_140815C10<unsigned int,2> t60,t80;InlineArray_140815C10<unsigned long long,14> tA0;char n128;long long n130;Object_140815C10();};
// 0x0000000140815C10
Object_140815C10::Object_140815C10():b10(false),n18(0),n58(0),n128(-1),n130(-1){}

