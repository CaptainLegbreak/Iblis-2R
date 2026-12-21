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

class Message_1407408A0_38 : public ::google::protobuf::Message
{
public:
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::uint32 field_20() const { return field_20_; }
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::string& field_18() const { return *field_18_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field_18_;   // 0x18
    ::google::protobuf::uint32 field_20_;   // 0x20
};

__forceinline ::google::protobuf::uint8* Message_1407408A0_38::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // optional uint32 field_20 = 1;
  if (has_field_20()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(1, this->field_20(), target);
  }

  // optional string field_18 = 2;
  if (has_field_18()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(2, this->field_18(), target);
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
__forceinline uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_1407408A0_38>(int field_number, const Message_1407408A0_38& value, uint8* target) {
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(value.Message_1407408A0_38::GetCachedSize(), target);
  return value.Message_1407408A0_38::SerializeWithCachedSizesToArray(target);
}
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1407408A0 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::string& field_18() const { return *field_18_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::string& field_20() const { return *field_20_; }
    inline bool has_field_28() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline bool field_28() const { return field_28_; }
    inline bool has_field_29() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline bool field_29() const { return field_29_; }
    inline bool has_field_2a() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline bool field_2a() const { return field_2a_; }
    inline bool has_field_2c() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline ::google::protobuf::uint32 field_2c() const { return field_2c_; }
    inline bool has_field_30() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline const ::google::protobuf::string& field_30() const { return *field_30_; }
    inline bool has_field_2b() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline bool field_2b() const { return field_2b_; }
    inline bool has_field_38() const { return (_has_bits_[0] & 0x00000100u) != 0; }
    inline const Message_1407408A0_38& field_38() const { return field_38_ != NULL ? *field_38_ : *default_instance_->field_38_; }
    inline bool has_field_40() const { return (_has_bits_[0] & 0x00000200u) != 0; }
    inline ::google::protobuf::uint32 field_40() const { return field_40_; }
    inline bool has_field_44() const { return (_has_bits_[0] & 0x00000400u) != 0; }
    inline ::google::protobuf::uint32 field_44() const { return field_44_; }
    inline bool has_field_50() const { return (_has_bits_[0] & 0x00000800u) != 0; }
    inline ::google::protobuf::uint32 field_50() const { return field_50_; }
    inline bool has_field_48() const { return (_has_bits_[0] & 0x00001000u) != 0; }
    inline const ::google::protobuf::string& field_48() const { return *field_48_; }
    inline bool has_field_54() const { return (_has_bits_[0] & 0x00002000u) != 0; }
    inline ::google::protobuf::uint32 field_54() const { return field_54_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_1407408A0* default_instance_;   // 0x0000000141DDCE18
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field_18_;   // 0x18
    ::google::protobuf::string* field_20_;   // 0x20
    bool field_28_;   // 0x28
    bool field_29_;   // 0x29
    bool field_2a_;   // 0x2A
    bool field_2b_;   // 0x2B
    ::google::protobuf::uint32 field_2c_;   // 0x2C
    ::google::protobuf::string* field_30_;   // 0x30
    Message_1407408A0_38* field_38_;   // 0x38
    ::google::protobuf::uint32 field_40_;   // 0x40
    ::google::protobuf::uint32 field_44_;   // 0x44
    ::google::protobuf::string* field_48_;   // 0x48
    ::google::protobuf::uint32 field_50_;   // 0x50
    ::google::protobuf::uint32 field_54_;   // 0x54
};

// 0x0000000140740650
::google::protobuf::uint8* Message_1407408A0::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // optional string field_18 = 1;
  if (has_field_18()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(1, this->field_18(), target);
  }

  // optional string field_20 = 2;
  if (has_field_20()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(2, this->field_20(), target);
  }

  // optional bool field_28 = 3;
  if (has_field_28()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(3, this->field_28(), target);
  }

  // optional bool field_29 = 4;
  if (has_field_29()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(4, this->field_29(), target);
  }

  // optional bool field_2a = 5;
  if (has_field_2a()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(5, this->field_2a(), target);
  }

  // optional uint32 field_2c = 6;
  if (has_field_2c()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(6, this->field_2c(), target);
  }

  // optional string field_30 = 7;
  if (has_field_30()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(7, this->field_30(), target);
  }

  // optional bool field_2b = 8;
  if (has_field_2b()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(8, this->field_2b(), target);
  }

  // optional .Message_1407408A0_38 field_38 = 9;
  if (has_field_38()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        9, this->field_38(), target);
  }

  // optional uint32 field_40 = 10;
  if (has_field_40()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(10, this->field_40(), target);
  }

  // optional uint32 field_44 = 11;
  if (has_field_44()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(11, this->field_44(), target);
  }

  // optional uint32 field_50 = 12;
  if (has_field_50()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(12, this->field_50(), target);
  }

  // optional string field_48 = 13;
  if (has_field_48()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(13, this->field_48(), target);
  }

  // optional uint32 field_54 = 14;
  if (has_field_54()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(14, this->field_54(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  return target;
}
