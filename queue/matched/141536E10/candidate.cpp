// Json::Value::asBool from the published source of JsonCpp 0.5.0 (src/lib_json/json_value.cpp), with its class cut down
// to what is used here. JsonCpp 0.5.0 is in the public domain. Its class is Json::Value.

struct Map_141536E10
{
    void* pHead;
    unsigned long long nSize;   // 0x08
    unsigned long long size() const { return nSize; }
};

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
        Map_141536E10* map_;
    } value_;           // 0x00
    Type type_;         // 0x08

    bool asBool() const;
};

// 0x0000000141536E10
bool JsonValue_141536D60::asBool() const
{
    switch (type_)
    {
    case nullValue:
        return false;
    case intValue:
    case uintValue:
        return value_.int_ != 0;
    case realValue:
        return value_.real_ != 0.0;
    case booleanValue:
        return value_.bool_;
    case stringValue:
        return value_.string_ && value_.string_[0] != 0;
    case arrayValue:
    case objectValue:
        return value_.map_->size() != 0;
    }
    return false;
}
