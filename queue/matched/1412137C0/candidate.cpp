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

class Message_1412138B0 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_14118F2C0& field_18() const { return field_18_ != NULL ? *field_18_ : *default_instance_->field_18_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline bool field_20() const { return field_20_; }
    inline bool has_field_21() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline bool field_21() const { return field_21_; }
    inline bool has_field_22() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline bool field_22() const { return field_22_; }
    inline bool has_field_24() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline ::google::protobuf::uint32 field_24() const { return field_24_; }
    inline bool has_field_23() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline bool field_23() const { return field_23_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_1412138B0* default_instance_;   // 0x0000000141E0FF20
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_14118F2C0* field_18_;   // 0x18
    bool field_20_;   // 0x20
    bool field_21_;   // 0x21
    bool field_22_;   // 0x22
    bool field_23_;   // 0x23
    ::google::protobuf::uint32 field_24_;   // 0x24
};

// 0x00000001412137C0
::google::protobuf::uint8* Message_1412138B0::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // optional .Message_14118F2C0 field_18 = 1;
  if (has_field_18()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        1, this->field_18(), target);
  }

  // optional bool field_20 = 2;
  if (has_field_20()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(2, this->field_20(), target);
  }

  // optional bool field_21 = 3;
  if (has_field_21()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(3, this->field_21(), target);
  }

  // optional bool field_22 = 4;
  if (has_field_22()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(4, this->field_22(), target);
  }

  // optional fixed32 field_24 = 5;
  if (has_field_24()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteFixed32ToArray(5, this->field_24(), target);
  }

  // optional bool field_23 = 6;
  if (has_field_23()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(6, this->field_23(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  return target;
}
