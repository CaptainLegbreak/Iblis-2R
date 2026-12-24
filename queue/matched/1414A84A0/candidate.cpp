// Json::Value::operator= from the published source of JsonCpp 0.5.0 (src/lib_json/json_value.cpp),
// with its class cut down to what is used here. It is JsonCpp's own code, not a reconstruction.
// JsonCpp 0.5.0 is in the public domain. Its class is Json::Value; the name here is the one the other units use.

#include <utility>

enum ValueType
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

class JsonValue_1412DD920
{
public:
    JsonValue_1412DD920(const JsonValue_1412DD920& other);   // 0x00000001414A80F0
    ~JsonValue_1412DD920();   // 0x00000001414A83A0

    JsonValue_1412DD920& operator=(const JsonValue_1412DD920& other);

    /// Swap values.
    /// \note Currently, comments are intentionally not swapped, for
    /// both logic and efficiency.
    void swap(JsonValue_1412DD920& other)
    {
        ValueType temp = type_;
        type_ = other.type_;
        other.type_ = temp;
        std::swap(value_, other.value_);
        int temp2 = allocated_;
        allocated_ = other.allocated_;
        other.allocated_ = temp2;
    }

private:
    union ValueHolder
    {
        int int_;
        unsigned int uint_;
        double real_;
        bool bool_;
        char* string_;
        void* map_;
    } value_;                  // 0x00
    ValueType type_ : 8;       // 0x08
    int allocated_ : 1;
    void* comments_;           // 0x10
};

// 0x00000001414A84A0
JsonValue_1412DD920& JsonValue_1412DD920::operator=(const JsonValue_1412DD920& other)
{
    JsonValue_1412DD920 temp(other);
    swap(temp);
    return *this;
}
