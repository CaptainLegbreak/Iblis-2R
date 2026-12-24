// Json::Value::isString from the published source of JsonCpp 0.5.0 (src/lib_json/json_value.cpp), with its class cut down
// to what is used here. JsonCpp 0.5.0 is in the public domain. Its class is Json::Value.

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

    bool isString() const;
};

// 0x00000001415377C0
bool JsonValue_141536D60::isString() const
{
    return type_ == stringValue;
}
