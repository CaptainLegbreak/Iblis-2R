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

class Message_14118F2C0 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_14118F2C0>(int field_number, const Message_14118F2C0& value, uint8* target);   // 0x000000014118EFD0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_141196460 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_141196460>(int field_number, const Message_141196460& value, uint8* target);   // 0x0000000141196360
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_141220F50 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_14118F2C0& field_18() const { return field_18_ != NULL ? *field_18_ : *default_instance_->field_18_; }
    inline int field_20_size() const { return field_20_.size(); }
    inline const Message_14118F2C0& field_20(int index) const { return field_20_.Get(index); }
    inline int field_38_size() const { return field_38_.size(); }
    inline ::google::protobuf::uint32 field_38(int index) const { return field_38_.Get(index); }
    inline int field_48_size() const { return field_48_.size(); }
    inline const Message_141196460& field_48(int index) const { return field_48_.Get(index); }
    inline bool has_field_60() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline ::google::protobuf::uint64 field_60() const { return field_60_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_141220F50* default_instance_;   // 0x0000000141E0FF50
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_14118F2C0* field_18_;   // 0x18
    ::google::protobuf::RepeatedPtrField< Message_14118F2C0 > field_20_;   // 0x20
    ::google::protobuf::RepeatedField< ::google::protobuf::uint32 > field_38_;   // 0x38
    ::google::protobuf::RepeatedPtrField< Message_141196460 > field_48_;   // 0x48
    ::google::protobuf::uint64 field_60_;   // 0x60
};

// 0x0000000141220E00
::google::protobuf::uint8* Message_141220F50::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // optional .Message_14118F2C0 field_18 = 1;
  if (has_field_18()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        1, this->field_18(), target);
  }

  // repeated .Message_14118F2C0 field_20 = 2;
  for (int i = 0; i < this->field_20_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        2, this->field_20(i), target);
  }

  // repeated fixed32 field_38 = 3;
  for (int i = 0; i < this->field_38_size(); i++) {
    target = ::google::protobuf::internal::Inline_WriteFixed32ToArray(3, this->field_38(i), target);
  }

  // repeated .Message_141196460 field_48 = 4;
  for (int i = 0; i < this->field_48_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        4, this->field_48(i), target);
  }

  // optional uint64 field_60 = 5;
  if (has_field_60()) {
    target = ::google::protobuf::internal::Inline_WriteUInt64ToArray(5, this->field_60(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  return target;
}
