// google::protobuf::UnknownFieldSet as protobuf 2.5/2.6 declares it (BSD-3-Clause, Google Inc.): the
// _unknown_fields_ member of every generated message. Only what the image's messages use, with its address.
#pragma once
#include "google/protobuf/stubs/common.h"

namespace google {
namespace protobuf {

class UnknownField;

class UnknownFieldSet
{
public:
    inline const UnknownField& field(int index) const;
    inline int field_count() const;   // out of line in this image (0x140A6C3E0): wire_format_ltcg.h

    ~UnknownFieldSet();   // 0x0000000140A7CCF0

    void AddVarint(int number, unsigned long long value);   // 0x0000000140A7D050

    inline bool empty() const { return fields_ == NULL || fields_->nSize == 0; }

    // For field_count's out-of-line copy (wire_format_ltcg.h).
    inline bool empty_fields() const { return fields_ == NULL; }
    inline int field_vector_size() const { return static_cast<int>(fields_->nSize); }

private:
    // std::vector<UnknownField>* in 2.6; Blizzard's vector keeps its size after the data pointer
    struct Fields
    {
        UnknownField* pData;
        unsigned long long nSize;
    };
    Fields* fields_;
};

// protobuf 2.6.1's UnknownField: the field number, its type, and the value (16 bytes).
class UnknownField
{
public:
    enum Type {
        TYPE_VARINT,
        TYPE_FIXED32,
        TYPE_FIXED64,
        TYPE_LENGTH_DELIMITED,
        TYPE_GROUP
    };

    inline int number() const { return number_; }
    inline Type type() const { return static_cast<Type>(type_); }

    inline unsigned long long varint() const { return varint_; }
    inline unsigned int fixed32() const { return fixed32_; }
    inline unsigned long long fixed64() const { return fixed64_; }
    inline const string& length_delimited() const { return *length_delimited_; }
    inline const UnknownFieldSet& group() const { return *group_; }

private:
    unsigned int number_;           // 0x00
    unsigned int type_;             // 0x04
    union {
        unsigned long long varint_;
        unsigned int fixed32_;
        unsigned long long fixed64_;
        string* length_delimited_;
        UnknownFieldSet* group_;
    };                              // 0x08
};

inline const UnknownField& UnknownFieldSet::field(int index) const
{
    return fields_->pData[index];
}

}  // namespace protobuf
}  // namespace google
