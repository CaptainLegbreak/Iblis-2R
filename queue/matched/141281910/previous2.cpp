// A protobuf 2.6 generated message's SerializeWithCachedSizesToArray
// as protoc 2.6.1 writes it (drafted by tools/pbtoarray.py from the tags and writers of the original).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_lite_array_ltcg.h"
#include "google/protobuf/wire_format.h"

class Message_141281A40_18 : public ::google::protobuf::Message
{
public:
    inline bool has_case1() const { return union_18_case_ == 1; }
    inline const ::google::protobuf::string& case1() const { return *union_18_.case1_; }
    inline bool has_case2() const { return union_18_case_ == 2; }
    inline ::google::protobuf::uint32 case2() const { return union_18_.case2_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    union { ::google::protobuf::string* case1_; ::google::protobuf::uint32 case2_; } union_18_;   // 0x18
    ::google::protobuf::uint32 union_18_case_;   // 0x20
};

__forceinline ::google::protobuf::uint8* Message_141281A40_18::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // optional string case1 = 1;
  if (has_case1()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(1, this->case1(), target);
  }

  // optional uint32 case2 = 2;
  if (has_case2()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(2, this->case2(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  return target;
}

namespace google {
namespace protobuf {
namespace internal {
template <>
__forceinline uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_141281A40_18>(int field_number, const Message_141281A40_18& value, uint8* target) {
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(value.Message_141281A40_18::GetCachedSize(), target);
  return value.Message_141281A40_18::SerializeWithCachedSizesToArray(target);
}
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_141281A40 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_141281A40_18& field_18() const { return field_18_ != NULL ? *field_18_ : *default_instance_->field_18_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline bool field_20() const { return field_20_; }
    inline bool has_field_21() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline bool field_21() const { return field_21_; }
    inline bool has_field_22() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline bool field_22() const { return field_22_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_141281A40* default_instance_;   // 0x0000000141E10328
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_141281A40_18* field_18_;   // 0x18
    bool field_20_;   // 0x20
    bool field_21_;   // 0x21
    bool field_22_;   // 0x22
};

// 0x0000000141281910
::google::protobuf::uint8* Message_141281A40::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // optional .Message_141281A40_18 field_18 = 1;
  if (has_field_18()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        1, this->field_18(), target);
  }

  // optional bool field_20 = 2;
  if (has_field_20()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(2, this->field_20(), target);
  }

  // optional bool field_21 = 3;
  if (has_field_21()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(3, this->field_21(), target);
  }

  // optional bool field_22 = 4;
  if (has_field_22()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(4, this->field_22(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  return target;
}
