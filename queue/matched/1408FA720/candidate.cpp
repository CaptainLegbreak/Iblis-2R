namespace
{
// The verified base constructor, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
template<class T,unsigned long long N>struct InlineArray_140886FB0 {T* pData;unsigned long long nCount,nCapacity;T a[N];InlineArray_140886FB0():pData(a),nCount(0),nCapacity((1ull<<63)|N){} };
struct Object_140886FB0 {char unk0[0x10];bool b10;unsigned long long n18;InlineArray_140886FB0<unsigned long long,4> t20;int n58;InlineArray_140886FB0<unsigned int,2> t60,t80;InlineArray_140886FB0<unsigned long long,14> tA0;char n128;long long n130;__declspec(noinline) Object_140886FB0();};
// 0x0000000140886FB0
Object_140886FB0::Object_140886FB0():b10(false),n18(0),n58(0),n128(-1),n130(-1){}
}

struct Slots_1408FA720
{
    void* a[9];

    Slots_1408FA720()
    {
        for (int i = 0; i < 9; ++i)
            a[i] = nullptr;
    }
};

struct sub_00000001408FA720_Object : Object_140886FB0
{
    Slots_1408FA720 tSlots;                 // 0x138

    sub_00000001408FA720_Object();
};

// The base constructor, then nine empty slots.
// 0x00000001408FA720
sub_00000001408FA720_Object::sub_00000001408FA720_Object()
{
}
