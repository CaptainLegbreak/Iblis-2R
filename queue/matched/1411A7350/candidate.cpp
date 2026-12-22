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

class Message_1411ADC60 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_1411ADC60>(int field_number, const Message_1411ADC60& value, uint8* target);   // 0x00000001411ADA60
}  // namespace internal
}  // namespace protobuf
}  // namespace google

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

class Message_1411ADD70 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_1411ADD70>(int field_number, const Message_1411ADD70& value, uint8* target);   // 0x00000001411ADB50
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1411A74D0 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_1411ADC60& field_18() const { return field_18_ != NULL ? *field_18_ : *default_instance_->field_18_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const Message_1411AD2E0& field_20() const { return field_20_ != NULL ? *field_20_ : *default_instance_->field_20_; }
    inline bool has_field_28() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const ::google::protobuf::string& field_28() const { return *field_28_; }
    inline bool has_field_48() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline ::google::protobuf::int32 field_48() const { return field_48_; }
    inline int field_30_size() const { return field_30_.size(); }
    inline const Message_1411ACCC0& field_30(int index) const { return field_30_.Get(index); }
    inline bool has_field_4c() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline ::google::protobuf::uint32 field_4c() const { return field_4c_; }
    inline bool has_case110() const { return union_50_case_ == 110; }
    inline const Message_1411ADD70& case110() const { return *union_50_.case110_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_1411A74D0* default_instance_;   // 0x0000000141E0F9C0
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_1411ADC60* field_18_;   // 0x18
    Message_1411AD2E0* field_20_;   // 0x20
    ::google::protobuf::string* field_28_;   // 0x28
    ::google::protobuf::RepeatedPtrField< Message_1411ACCC0 > field_30_;   // 0x30
    ::google::protobuf::int32 field_48_;   // 0x48
    ::google::protobuf::uint32 field_4c_;   // 0x4C
    union { Message_1411ADD70* case110_; } union_50_;   // 0x50
    ::google::protobuf::uint32 union_50_case_;   // 0x58
};

// 0x00000001411A7350
::google::protobuf::uint8* Message_1411A74D0::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // optional .Message_1411ADC60 field_18 = 1;
  if (has_field_18()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        1, this->field_18(), target);
  }

  // optional .Message_1411AD2E0 field_20 = 2;
  if (has_field_20()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        2, this->field_20(), target);
  }

  // optional string field_28 = 3;
  if (has_field_28()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(3, this->field_28(), target);
  }

  // optional int32 field_48 = 4;
  if (has_field_48()) {
    target = ::google::protobuf::internal::Inline_WriteInt32ToArray(4, this->field_48(), target);
  }

  // repeated .Message_1411ACCC0 field_30 = 5;
  for (int i = 0; i < this->field_30_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        5, this->field_30(i), target);
  }

  // optional uint32 field_4c = 6;
  if (has_field_4c()) {
    target = ::google::protobuf::internal::Inline_WriteUInt32ToArray(6, this->field_4c(), target);
  }

  // optional .Message_1411ADD70 case110 = 110;
  if (has_case110()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        110, this->case110(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  return target;
}
