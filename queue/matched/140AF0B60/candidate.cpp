struct __std_type_info_data
{
    const char* _UndecoratedName;
    const char _DecoratedName[1];
};

extern "C" int __cdecl __std_type_info_compare(const __std_type_info_data* _Lhs, const __std_type_info_data* _Rhs);   // 0x000000014156FA50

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

struct Object_140AF0B60
{
    virtual ~Object_140AF0B60();
};

// 0x0000000140AF0B60
bool sub_0000000140AF0B60(const Object_140AF0B60* pFirst, const Object_140AF0B60* pSecond)
{
    const type_info& tFirst = typeid(*pFirst);
    return tFirst == typeid(*pSecond);
}
