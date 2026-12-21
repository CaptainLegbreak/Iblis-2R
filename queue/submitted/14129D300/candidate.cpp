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

class Message_141199B20 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_141199B20>(int field_number, const Message_141199B20& value, uint8* target);   // 0x0000000141199A20
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_14129D480_50 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::string& field_18() const { return *field_18_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field_18_;   // 0x18
};

__forceinline ::google::protobuf::uint8* Message_14129D480_50::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // optional string field_18 = 3;
  if (has_field_18()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(3, this->field_18(), target);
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
__forceinline uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_14129D480_50>(int field_number, const Message_14129D480_50& value, uint8* target) {
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(value.Message_14129D480_50::GetCachedSize(), target);
  return value.Message_14129D480_50::SerializeWithCachedSizesToArray(target);
}
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_14129D480 : public ::google::protobuf::Message
{
public:
    inline int field_18_size() const { return field_18_.size(); }
    inline const Message_141199B20& field_18(int index) const { return field_18_.Get(index); }
    inline int field_30_size() const { return field_30_.size(); }
    inline ::google::protobuf::uint32 field_30(int index) const { return field_30_.Get(index); }
    inline bool has_field_48() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline ::google::protobuf::uint64 field_48() const { return field_48_; }
    inline bool has_field_50() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline const Message_14129D480_50& field_50() const { return field_50_ != NULL ? *field_50_ : *default_instance_->field_50_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_14129D480* default_instance_;   // 0x0000000141E10430
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::RepeatedPtrField< Message_141199B20 > field_18_;   // 0x18
    ::google::protobuf::RepeatedField< ::google::protobuf::uint32 > field_30_;   // 0x30
    mutable int _field_30_cached_byte_size_;   // 0x40
    ::google::protobuf::uint64 field_48_;   // 0x48
    Message_14129D480_50* field_50_;   // 0x50
};

// 0x000000014129D300
::google::protobuf::uint8* Message_14129D480::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // repeated .Message_141199B20 field_18 = 1;
  for (int i = 0; i < this->field_18_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        1, this->field_18(i), target);
  }

  // repeated uint32 field_30 = 2 [packed = true];
  if (this->field_30_size() > 0) {
    target = ::google::protobuf::internal::WireFormatLite::WriteTagToArray(
      2,
      ::google::protobuf::internal::WireFormatLite::WIRETYPE_LENGTH_DELIMITED,
      target);
    target = ::google::protobuf::io::CodedOutputStream::WriteVarint32ToArray(
      _field_30_cached_byte_size_, target);
  }
  for (int i = 0; i < this->field_30_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32NoTagToArray(this->field_30(i), target);
  }

  // optional uint64 field_48 = 3;
  if (has_field_48()) {
    target = ::google::protobuf::internal::Inline_WriteUInt64ToArray(3, this->field_48(), target);
  }

  // optional .Message_14129D480_50 field_50 = 4;
  if (has_field_50()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        4, this->field_50(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  return target;
}
