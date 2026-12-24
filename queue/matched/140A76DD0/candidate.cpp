struct __std_type_info_data
{
    const char* _UndecoratedName;
    const char _DecoratedName[1];
};

extern "C" int __cdecl __std_type_info_compare(const __std_type_info_data* _Lhs, const __std_type_info_data* _Rhs);   // 0x00000001414E1410

class type_info
{
public:
    bool operator==(const type_info& _Other) const noexcept
    {
        return __std_type_info_compare(&_Data, &_Other._Data) == 0;
    }

    virtual ~type_info() noexcept;

private:
    mutable __std_type_info_data _Data;
};

struct Object_140A76DD0
{
    virtual ~Object_140A76DD0();
};

// 0x0000000140A76DD0
bool sub_0000000140A76DD0(const Object_140A76DD0* pFirst, const Object_140A76DD0* pSecond)
{
    const type_info& tFirst = typeid(*pFirst);
    return tFirst == typeid(*pSecond);
}
