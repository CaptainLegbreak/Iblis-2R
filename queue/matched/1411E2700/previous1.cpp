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

class Message_14118E1C0 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_14118E1C0>(int field_number, const Message_14118E1C0& value, uint8* target);   // 0x000000014118E0E0
}  // namespace internal
}  // namespace protobuf
}  // namespace google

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

class Object_1411E2040 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_14118E1C0& field_18() const { return field_18_ != NULL ? *field_18_ : *default_instance_->field_18_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const Message_1411ADC60& field_20() const { return field_20_ != NULL ? *field_20_ : *default_instance_->field_20_; }
    inline bool has_field_28() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline bool field_28() const { return field_28_; }
    inline bool has_field_29() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline bool field_29() const { return field_29_; }
    inline bool has_field_2a() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline bool field_2a() const { return field_2a_; }
    inline bool has_field_2b() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline bool field_2b() const { return field_2b_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Object_1411E2040* default_instance_;   // 0x0000000141E0FD70
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_14118E1C0* field_18_;   // 0x18
    Message_1411ADC60* field_20_;   // 0x20
    bool field_28_;   // 0x28
    bool field_29_;   // 0x29
    bool field_2a_;   // 0x2A
    bool field_2b_;   // 0x2B
};

// 0x00000001411E2700
::google::protobuf::uint8* Object_1411E2040::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // optional .Message_14118E1C0 field_18 = 1;
  if (has_field_18()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        1, this->field_18(), target);
  }

  // optional .Message_1411ADC60 field_20 = 2;
  if (has_field_20()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        2, this->field_20(), target);
  }

  // optional bool field_28 = 5;
  if (has_field_28()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(5, this->field_28(), target);
  }

  // optional bool field_29 = 6;
  if (has_field_29()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(6, this->field_29(), target);
  }

  // optional bool field_2a = 7;
  if (has_field_2a()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(7, this->field_2a(), target);
  }

  // optional bool field_2b = 8;
  if (has_field_2b()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(8, this->field_2b(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  return target;
}
