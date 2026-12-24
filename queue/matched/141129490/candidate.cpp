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

class Message_141128600 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_141128600>(int field_number, const Message_141128600& value, uint8* target);   // 0x0000000141128520
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1406A88E0 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_1406A88E0>(int field_number, const Message_1406A88E0& value, uint8* target);   // 0x0000000141109F60
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_141129490 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::string& field_18() const { return *field_18_; }
    inline bool has_field_50() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint32 field_50() const { return field_50_; }
    inline int field_20_size() const { return field_20_.size(); }
    inline const Message_141128600& field_20(int index) const { return field_20_.Get(index); }
    inline int field_38_size() const { return field_38_.size(); }
    inline const Message_1406A88E0& field_38(int index) const { return field_38_.Get(index); }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field_18_;   // 0x18
    ::google::protobuf::RepeatedPtrField< Message_141128600 > field_20_;   // 0x20
    ::google::protobuf::RepeatedPtrField< Message_1406A88E0 > field_38_;   // 0x38
    ::google::protobuf::uint32 field_50_;   // 0x50
};

__forceinline ::google::protobuf::uint8* Message_141129490::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // optional string field_18 = 1;
  if (has_field_18()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(1, this->field_18(), target);
  }

  // optional fixed32 field_50 = 2;
  if (has_field_50()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteFixed32ToArray(2, this->field_50(), target);
  }

  // repeated .Message_141128600 field_20 = 3;
  for (int i = 0; i < this->field_20_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        3, this->field_20(i), target);
  }

  // repeated .Message_1406A88E0 field_38 = 6;
  for (int i = 0; i < this->field_38_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        6, this->field_38(i), target);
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
// 0x0000000141129490
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_141129490>(int field_number, const Message_141129490& value, uint8* target)
{
  target = WriteTagToArray(110, WIRETYPE_LENGTH_DELIMITED, target);   // the one its caller passes (LTCG)
  target = io::CodedOutputStream::WriteVarint32ToArray(value.Message_141129490::GetCachedSize(), target);
  return value.Message_141129490::SerializeWithCachedSizesToArray(target);
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
