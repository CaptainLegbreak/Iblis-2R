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

class Message_14127A430 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_14127A430>(int field_number, const Message_14127A430& value, uint8* target);   // 0x000000014127A360
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_141277280 : public ::google::protobuf::Message
{
public:
    inline int field_18_size() const { return field_18_.size(); }
    inline ::google::protobuf::uint32 field_18(int index) const { return field_18_.Get(index); }
    inline int field_30_size() const { return field_30_.size(); }
    inline const Message_14127A430& field_30(int index) const { return field_30_.Get(index); }
    inline int field_48_size() const { return field_48_.size(); }
    inline const Message_14127A430& field_48(int index) const { return field_48_.Get(index); }
    inline int field_60_size() const { return field_60_.size(); }
    inline const Message_14127A430& field_60(int index) const { return field_60_.Get(index); }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::RepeatedField< ::google::protobuf::uint32 > field_18_;   // 0x18
    mutable int _field_18_cached_byte_size_;   // 0x28
    ::google::protobuf::RepeatedPtrField< Message_14127A430 > field_30_;   // 0x30
    ::google::protobuf::RepeatedPtrField< Message_14127A430 > field_48_;   // 0x48
    ::google::protobuf::RepeatedPtrField< Message_14127A430 > field_60_;   // 0x60
};

// 0x0000000141277120
::google::protobuf::uint8* Message_141277280::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // repeated fixed32 field_18 = 1 [packed = true];
  if (this->field_18_size() > 0) {
    target = ::google::protobuf::internal::WireFormatLite::WriteTagToArray(
      1,
      ::google::protobuf::internal::WireFormatLite::WIRETYPE_LENGTH_DELIMITED,
      target);
    target = ::google::protobuf::io::CodedOutputStream::WriteVarint32ToArray(
      _field_18_cached_byte_size_, target);
  }
  for (int i = 0; i < this->field_18_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::WriteFixed32NoTagToArray(this->field_18(i), target);
  }

  // repeated .Message_14127A430 field_30 = 2;
  for (int i = 0; i < this->field_30_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        2, this->field_30(i), target);
  }

  // repeated .Message_14127A430 field_48 = 3;
  for (int i = 0; i < this->field_48_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        3, this->field_48(i), target);
  }

  // repeated .Message_14127A430 field_60 = 4;
  for (int i = 0; i < this->field_60_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        4, this->field_60(i), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  return target;
}
