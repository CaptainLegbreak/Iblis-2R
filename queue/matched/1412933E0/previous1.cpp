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

class Message_141293530_18 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline float field_18() const { return field_18_; }
    inline bool has_field_1c() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline float field_1c() const { return field_1c_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    float field_18_;   // 0x18
    float field_1c_;   // 0x1C
};

__forceinline ::google::protobuf::uint8* Message_141293530_18::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // optional float field_18 = 1;
  if (has_field_18()) {
    target = ::google::protobuf::internal::Inline_WriteFloatToArray(1, this->field_18(), target);
  }

  // optional float field_1c = 2;
  if (has_field_1c()) {
    target = ::google::protobuf::internal::Inline_WriteFloatToArray(2, this->field_1c(), target);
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
__forceinline uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_141293530_18>(int field_number, const Message_141293530_18& value, uint8* target) {
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(value.Message_141293530_18::GetCachedSize(), target);
  return value.Message_141293530_18::SerializeWithCachedSizesToArray(target);
}
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_141293530 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_141293530_18& field_18() const { return field_18_ != NULL ? *field_18_ : *default_instance_->field_18_; }
    inline int field_20_size() const { return field_20_.size(); }
    inline float field_20(int index) const { return field_20_.Get(index); }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_141293530* default_instance_;   // 0x0000000141E103E0
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_141293530_18* field_18_;   // 0x18
    ::google::protobuf::RepeatedField< float > field_20_;   // 0x20
};

// 0x00000001412933E0
::google::protobuf::uint8* Message_141293530::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // optional .Message_141293530_18 field_18 = 1;
  if (has_field_18()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        1, this->field_18(), target);
  }

  // repeated float field_20 = 2;
  for (int i = 0; i < this->field_20_size(); i++) {
    target = ::google::protobuf::internal::Inline_WriteFloatToArray(2, this->field_20(i), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  return target;
}
