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

class Message_141267FE0 : public ::google::protobuf::Message
{
public:
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;   // 0x0000000141267D70
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
};

namespace google {
namespace protobuf {
namespace internal {
template <>
__forceinline uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_141267FE0>(int field_number, const Message_141267FE0& value, uint8* target) {
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(value.Message_141267FE0::GetCachedSize(), target);
  return value.Message_141267FE0::SerializeWithCachedSizesToArray(target);
}
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_141269050 : public ::google::protobuf::Message
{
public:
    inline int field_18_size() const { return field_18_.size(); }
    inline const Message_141267FE0& field_18(int index) const { return field_18_.Get(index); }
    inline bool has_field_30() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint32 field_30() const { return field_30_; }
    inline bool has_field_34() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline ::google::protobuf::uint32 field_34() const { return field_34_; }
    inline bool has_field_38() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline ::google::protobuf::uint32 field_38() const { return field_38_; }
    inline bool has_field_3c() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline float field_3c() const { return field_3c_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::RepeatedPtrField< Message_141267FE0 > field_18_;   // 0x18
    ::google::protobuf::uint32 field_30_;   // 0x30
    ::google::protobuf::uint32 field_34_;   // 0x34
    ::google::protobuf::uint32 field_38_;   // 0x38
    float field_3c_;   // 0x3C
};

// 0x0000000141268EF0
::google::protobuf::uint8* Message_141269050::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // repeated .Message_141267FE0 field_18 = 1;
  for (int i = 0; i < this->field_18_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        1, this->field_18(i), target);
  }

  // optional uint32 field_30 = 2;
  if (has_field_30()) {
    target = ::google::protobuf::internal::Inline_WriteUInt32ToArray(2, this->field_30(), target);
  }

  // optional uint32 field_34 = 3;
  if (has_field_34()) {
    target = ::google::protobuf::internal::Inline_WriteUInt32ToArray(3, this->field_34(), target);
  }

  // optional uint32 field_38 = 4;
  if (has_field_38()) {
    target = ::google::protobuf::internal::Inline_WriteUInt32ToArray(4, this->field_38(), target);
  }

  // optional float field_3c = 5;
  if (has_field_3c()) {
    target = ::google::protobuf::internal::Inline_WriteFloatToArray(5, this->field_3c(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  return target;
}
