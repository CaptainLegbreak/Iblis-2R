// The Debug build's source for this function (Iblis-2R-Debug 0x1434C9700) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
#include <typeinfo>
struct __std_type_info_data;
extern "C" int __cdecl __std_type_info_compare(const __std_type_info_data*, const __std_type_info_data*);   // 0x00000001414E1410
struct Object_1434C9700
{
    virtual void vf0();
    int n08;                            // 0x08
};

// 0x0000000140A9E7B0
bool sub_0000000140A9E7B0(Object_1434C9700* pArg1, Object_1434C9700* pArg2)
{
    return (pArg1 == pArg2 || (typeid(*pArg1) == typeid(*pArg2) && pArg1->n08 == pArg2->n08)) ? true : false;
}
