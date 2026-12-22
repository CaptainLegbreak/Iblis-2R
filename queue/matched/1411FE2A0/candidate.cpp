// WireFormatLite::WriteMessageNoVirtualToArray for a protobuf 2.6 generated message, out of line, with its serializer inlined
// as protoc 2.6.1 writes it (drafted by tools/pbtoarray.py from the tags and writers of the original).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_lite_array_ltcg.h"
#include "google/protobuf/wire_format.h"

class Message_1411A74D0 : public ::google::protobuf::Message
{
public:
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;   // 0x00000001411A7350
    // iblis: differs this is the message's SerializeWithCachedSizesToArray (slot 10 of its vtable), called directly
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
__forceinline uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_1411A74D0>(int field_number, const Message_1411A74D0& value, uint8* target) {
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(value.Message_1411A74D0::GetCachedSize(), target);
  return value.Message_1411A74D0::SerializeWithCachedSizesToArray(target);
}
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1411AAA20 : public ::google::protobuf::Message
{
public:
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;   // 0x00000001411AA8A0
    // iblis: differs this is the message's SerializeWithCachedSizesToArray (slot 10 of its vtable), called directly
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
__forceinline uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_1411AAA20>(int field_number, const Message_1411AAA20& value, uint8* target) {
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(value.Message_1411AAA20::GetCachedSize(), target);
  return value.Message_1411AAA20::SerializeWithCachedSizesToArray(target);
}
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1411FE2A0 : public ::google::protobuf::Message
{
public:
    inline int field_18_size() const { return field_18_.size(); }
    inline const Message_1411A74D0& field_18(int index) const { return field_18_.Get(index); }
    inline int field_30_size() const { return field_30_.size(); }
    inline const Message_1411AAA20& field_30(int index) const { return field_30_.Get(index); }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::RepeatedPtrField< Message_1411A74D0 > field_18_;   // 0x18
    ::google::protobuf::RepeatedPtrField< Message_1411AAA20 > field_30_;   // 0x30
};

__forceinline ::google::protobuf::uint8* Message_1411FE2A0::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // repeated .Message_1411A74D0 field_18 = 1;
  for (int i = 0; i < this->field_18_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        1, this->field_18(i), target);
  }

  // repeated .Message_1411AAA20 field_30 = 2;
  for (int i = 0; i < this->field_30_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        2, this->field_30(i), target);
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
// 0x00000001411FE2A0
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_1411FE2A0>(int field_number, const Message_1411FE2A0& value, uint8* target)
{
  target = WriteTagToArray(1, WIRETYPE_LENGTH_DELIMITED, target);   // the one its caller passes (LTCG)
  target = io::CodedOutputStream::WriteVarint32ToArray(value.Message_1411FE2A0::GetCachedSize(), target);
  return value.Message_1411FE2A0::SerializeWithCachedSizesToArray(target);
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
