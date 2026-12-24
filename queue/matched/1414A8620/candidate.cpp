extern "C" __declspec(noreturn) void __stdcall _CxxThrowException(void* pObject, _ThrowInfo* pInfo);
struct sub_0000000140A9F220_Error { void* vtbl; void* p8; void* p10; };
sub_0000000140A9F220_Error* sub_0000000140A9F220(sub_0000000140A9F220_Error* pError, const char* szMessage);   // 0x0000000140A9F220
extern _ThrowInfo g_0000000141897470;   // 0x0000000141897470

// A JSON value (JsonCpp's layout): the payload, then the type.
struct JsonValue_1414A8720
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

    unsigned int asUInt() const;
};

// 0x00000001414A8620
unsigned int JsonValue_1414A8720::asUInt() const
{
    switch (type_)
    {
    case nullValue:
        return 0;
    case intValue:
        if (value_.int_ < 0)
        {
            // non-original: JSON_ASSERT_MESSAGE throws; the project flags have no /EH, so the throw is written out
            sub_0000000140A9F220_Error tError;
            sub_0000000140A9F220(&tError, "Negative integer can not be converted to unsigned integer");
            _CxxThrowException(&tError, &g_0000000141897470);
        }
        return value_.int_;
    case uintValue:
        return value_.uint_;
    case realValue:
        if (!(value_.real_ >= 0 && value_.real_ <= 4294967295.0))
        {
            // non-original: as above
            sub_0000000140A9F220_Error tError;
            sub_0000000140A9F220(&tError, "Real out of unsigned integer range");
            _CxxThrowException(&tError, &g_0000000141897470);
        }
        return (unsigned int)value_.real_;
    case booleanValue:
        return value_.bool_ ? 1 : 0;
    case stringValue:
    case arrayValue:
    case objectValue:
    {
        // non-original: as above
        sub_0000000140A9F220_Error tError;
        sub_0000000140A9F220(&tError, "Type is not convertible to uint");
        _CxxThrowException(&tError, &g_0000000141897470);
    }
    }
    return 0;
}
