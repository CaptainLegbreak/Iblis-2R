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

class Message_14118CA30_60 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline bool field_18() const { return field_18_; }
    inline bool has_field_19() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline bool field_19() const { return field_19_; }
    inline bool has_field_1a() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline bool field_1a() const { return field_1a_; }
    inline bool has_field_1b() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline bool field_1b() const { return field_1b_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    bool field_18_;   // 0x18
    bool field_19_;   // 0x19
    bool field_1a_;   // 0x1A
    bool field_1b_;   // 0x1B
};

__forceinline ::google::protobuf::uint8* Message_14118CA30_60::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // optional bool field_18 = 1;
  if (has_field_18()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(1, this->field_18(), target);
  }

  // optional bool field_19 = 2;
  if (has_field_19()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(2, this->field_19(), target);
  }

  // optional bool field_1a = 3;
  if (has_field_1a()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(3, this->field_1a(), target);
  }

  // optional bool field_1b = 4;
  if (has_field_1b()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(4, this->field_1b(), target);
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
__forceinline uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_14118CA30_60>(int field_number, const Message_14118CA30_60& value, uint8* target) {
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(value.Message_14118CA30_60::GetCachedSize(), target);
  return value.Message_14118CA30_60::SerializeWithCachedSizesToArray(target);
}
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_14118CA30 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::string& field_18() const { return *field_18_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::string& field_20() const { return *field_20_; }
    inline bool has_field_28() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const ::google::protobuf::string& field_28() const { return *field_28_; }
    inline bool has_field_30() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline const ::google::protobuf::string& field_30() const { return *field_30_; }
    inline bool has_field_38() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline const ::google::protobuf::string& field_38() const { return *field_38_; }
    inline bool has_field_40() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline const ::google::protobuf::string& field_40() const { return *field_40_; }
    inline bool has_field_48() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline const ::google::protobuf::string& field_48() const { return *field_48_; }
    inline bool has_field_50() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline ::google::protobuf::uint32 field_50() const { return field_50_; }
    inline bool has_field_54() const { return (_has_bits_[0] & 0x00000100u) != 0; }
    inline ::google::protobuf::uint32 field_54() const { return field_54_; }
    inline bool has_field_58() const { return (_has_bits_[0] & 0x00000200u) != 0; }
    inline bool field_58() const { return field_58_; }
    inline bool has_field_59() const { return (_has_bits_[0] & 0x00000400u) != 0; }
    inline bool field_59() const { return field_59_; }
    inline bool has_field_5a() const { return (_has_bits_[0] & 0x00000800u) != 0; }
    inline bool field_5a() const { return field_5a_; }
    inline bool has_field_5b() const { return (_has_bits_[0] & 0x00001000u) != 0; }
    inline bool field_5b() const { return field_5b_; }
    inline bool has_field_5c() const { return (_has_bits_[0] & 0x00002000u) != 0; }
    inline bool field_5c() const { return field_5c_; }
    inline bool has_field_5d() const { return (_has_bits_[0] & 0x00004000u) != 0; }
    inline bool field_5d() const { return field_5d_; }
    inline bool has_field_60() const { return (_has_bits_[0] & 0x00008000u) != 0; }
    inline const Message_14118CA30_60& field_60() const { return field_60_ != NULL ? *field_60_ : *default_instance_->field_60_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_14118CA30* default_instance_;   // 0x0000000141E0F820
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field_18_;   // 0x18
    ::google::protobuf::string* field_20_;   // 0x20
    ::google::protobuf::string* field_28_;   // 0x28
    ::google::protobuf::string* field_30_;   // 0x30
    ::google::protobuf::string* field_38_;   // 0x38
    ::google::protobuf::string* field_40_;   // 0x40
    ::google::protobuf::string* field_48_;   // 0x48
    ::google::protobuf::uint32 field_50_;   // 0x50
    ::google::protobuf::uint32 field_54_;   // 0x54
    bool field_58_;   // 0x58
    bool field_59_;   // 0x59
    bool field_5a_;   // 0x5A
    bool field_5b_;   // 0x5B
    bool field_5c_;   // 0x5C
    bool field_5d_;   // 0x5D
    Message_14118CA30_60* field_60_;   // 0x60
};

// 0x000000014118C770
::google::protobuf::uint8* Message_14118CA30::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // optional string field_18 = 1;
  if (has_field_18()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(1, this->field_18(), target);
  }

  // optional string field_20 = 2;
  if (has_field_20()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(2, this->field_20(), target);
  }

  // optional string field_28 = 3;
  if (has_field_28()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(3, this->field_28(), target);
  }

  // optional string field_30 = 4;
  if (has_field_30()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(4, this->field_30(), target);
  }

  // optional string field_38 = 5;
  if (has_field_38()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(5, this->field_38(), target);
  }

  // optional string field_40 = 6;
  if (has_field_40()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(6, this->field_40(), target);
  }

  // optional string field_48 = 7;
  if (has_field_48()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(7, this->field_48(), target);
  }

  // optional uint32 field_50 = 8;
  if (has_field_50()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(8, this->field_50(), target);
  }

  // optional uint32 field_54 = 9;
  if (has_field_54()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(9, this->field_54(), target);
  }

  // optional bool field_58 = 10;
  if (has_field_58()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(10, this->field_58(), target);
  }

  // optional bool field_59 = 11;
  if (has_field_59()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(11, this->field_59(), target);
  }

  // optional bool field_5a = 12;
  if (has_field_5a()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(12, this->field_5a(), target);
  }

  // optional bool field_5b = 13;
  if (has_field_5b()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(13, this->field_5b(), target);
  }

  // optional bool field_5c = 14;
  if (has_field_5c()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(14, this->field_5c(), target);
  }

  // optional bool field_5d = 15;
  if (has_field_5d()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(15, this->field_5d(), target);
  }

  // optional .Message_14118CA30_60 field_60 = 16;
  if (has_field_60()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        16, this->field_60(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  return target;
}
