extern "C" __declspec(noreturn) void __stdcall _CxxThrowException(void* pObject, _ThrowInfo* pInfo);
struct sub_0000000140B18FB0_Error { void* vtbl; void* p8; void* p10; };
sub_0000000140B18FB0_Error* sub_0000000140B18FB0(sub_0000000140B18FB0_Error* pError, const char* szMessage);   // 0x0000000140B18FB0
extern _ThrowInfo g_0000000141985DC0;   // 0x0000000141985DC0

// A JSON value (JsonCpp's layout): the payload, then the type.
struct JsonValue_141536D60
{
    enum Type : signed char
    {
        nullValue = 0,
        intValue,
        uintValue,
        realValue,
        stringValue,
        booleanValue,
        arrayValue,
        objectValue
    };

    union
    {
        int int_;
        unsigned int uint_;
        double real_;
        bool bool_;
        char* string_;
    } value_;           // 0x00
    Type type_;         // 0x08

    int asInt() const;
};

// 0x0000000141536B60
int JsonValue_141536D60::asInt() const
{
    switch (type_)
    {
    case nullValue:
        return 0;
    case intValue:
        return value_.int_;
    case uintValue:
        if (!(value_.uint_ < (unsigned int)2147483647))
        {
            // non-original: JSON_ASSERT_MESSAGE throws; the project flags have no /EH, so the throw is written out
            sub_0000000140B18FB0_Error tError;
            sub_0000000140B18FB0(&tError, "integer out of signed integer range");
            _CxxThrowException(&tError, &g_0000000141985DC0);
        }
        return value_.uint_;
    case realValue:
        if (!(value_.real_ >= -2147483648.0 && value_.real_ <= 2147483647.0))
        {
            // non-original: as above
            sub_0000000140B18FB0_Error tError;
            sub_0000000140B18FB0(&tError, "Real out of signed integer range");
            _CxxThrowException(&tError, &g_0000000141985DC0);
        }
        return (int)value_.real_;
    case booleanValue:
        return value_.bool_ ? 1 : 0;
    case stringValue:
    case arrayValue:
    case objectValue:
    {
        // non-original: as above
        sub_0000000140B18FB0_Error tError;
        sub_0000000140B18FB0(&tError, "Type is not convertible to int");
        _CxxThrowException(&tError, &g_0000000141985DC0);
    }
    }
    return 0;
}
