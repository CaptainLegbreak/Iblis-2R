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

class Message_1411AD2E0 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_1411AD2E0>(int field_number, const Message_1411AD2E0& value, uint8* target);   // 0x00000001411AD100
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1411ACCC0 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_1411ACCC0>(int field_number, const Message_1411ACCC0& value, uint8* target);   // 0x00000001411ACBE0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1411AD3C0 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_1411AD3C0>(int field_number, const Message_1411AD3C0& value, uint8* target);   // 0x00000001411AD1D0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Object_1411A06D0 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_1411AD2E0& field_18() const { return field_18_ != NULL ? *field_18_ : *default_instance_->field_18_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::string& field_20() const { return *field_20_; }
    inline bool has_field_48() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline ::google::protobuf::int32 field_48() const { return field_48_; }
    inline int field_28_size() const { return field_28_.size(); }
    inline const Message_1411ACCC0& field_28(int index) const { return field_28_.Get(index); }
    inline bool has_field_40() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline const Message_1411AD3C0& field_40() const { return field_40_ != NULL ? *field_40_ : *default_instance_->field_40_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Object_1411A06D0* default_instance_;   // 0x0000000141E0FA20
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_1411AD2E0* field_18_;   // 0x18
    ::google::protobuf::string* field_20_;   // 0x20
    ::google::protobuf::RepeatedPtrField< Message_1411ACCC0 > field_28_;   // 0x28
    Message_1411AD3C0* field_40_;   // 0x40
    ::google::protobuf::int32 field_48_;   // 0x48
};

// 0x00000001411A0E90
::google::protobuf::uint8* Object_1411A06D0::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // optional .Message_1411AD2E0 field_18 = 1;
  if (has_field_18()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        1, this->field_18(), target);
  }

  // optional string field_20 = 2;
  if (has_field_20()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(2, this->field_20(), target);
  }

  // optional int32 field_48 = 3;
  if (has_field_48()) {
    target = ::google::protobuf::internal::Inline_WriteInt32ToArray(3, this->field_48(), target);
  }

  // repeated .Message_1411ACCC0 field_28 = 4;
  for (int i = 0; i < this->field_28_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        4, this->field_28(i), target);
  }

  // optional .Message_1411AD3C0 field_40 = 5;
  if (has_field_40()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        5, this->field_40(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  return target;
}
