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

class Message_14118FC60 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_14118FC60>(int field_number, const Message_14118FC60& value, uint8* target);   // 0x000000014118FB90
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_14117DF80_78 : public ::google::protobuf::Message
{
public:
    inline int field_18_size() const { return field_18_.size(); }
    inline ::google::protobuf::uint64 field_18(int index) const { return field_18_.Get(index); }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::RepeatedField< ::google::protobuf::uint64 > field_18_;   // 0x18
    mutable int _field_18_cached_byte_size_;   // 0x28
};

__forceinline ::google::protobuf::uint8* Message_14117DF80_78::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // repeated uint64 field_18 = 1 [packed = true];
  if (this->field_18_size() > 0) {
    target = ::google::protobuf::internal::WireFormatLite::WriteTagToArray(
      1,
      ::google::protobuf::internal::WireFormatLite::WIRETYPE_LENGTH_DELIMITED,
      target);
    target = ::google::protobuf::io::CodedOutputStream::WriteVarint32ToArray(
      _field_18_cached_byte_size_, target);
  }
  for (int i = 0; i < this->field_18_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64NoTagToArray(this->field_18(i), target);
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
__forceinline uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_14117DF80_78>(int field_number, const Message_14117DF80_78& value, uint8* target) {
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(value.Message_14117DF80_78::GetCachedSize(), target);
  return value.Message_14117DF80_78::SerializeWithCachedSizesToArray(target);
}
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_14117DF80 : public ::google::protobuf::Message
{
public:
    inline int field_18_size() const { return field_18_.size(); }
    inline const Message_14118FC60& field_18(int index) const { return field_18_.Get(index); }
    inline bool has_field_38() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint32 field_38() const { return field_38_; }
    inline bool has_field_30() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const ::google::protobuf::string& field_30() const { return *field_30_; }
    inline bool has_field_3c() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline ::google::protobuf::uint32 field_3c() const { return field_3c_; }
    inline bool has_field_40() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline const ::google::protobuf::string& field_40() const { return *field_40_; }
    inline bool has_field_48() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline const ::google::protobuf::string& field_48() const { return *field_48_; }
    inline bool has_field_50() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline bool field_50() const { return field_50_; }
    inline bool has_field_51() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline bool field_51() const { return field_51_; }
    inline bool has_field_52() const { return (_has_bits_[0] & 0x00000100u) != 0; }
    inline bool field_52() const { return field_52_; }
    inline bool has_field_54() const { return (_has_bits_[0] & 0x00000200u) != 0; }
    inline ::google::protobuf::int32 field_54() const { return field_54_; }
    inline bool has_field_58() const { return (_has_bits_[0] & 0x00000400u) != 0; }
    inline const ::google::protobuf::string& field_58() const { return *field_58_; }
    inline bool has_field_53() const { return (_has_bits_[0] & 0x00000800u) != 0; }
    inline bool field_53() const { return field_53_; }
    inline bool has_field_64() const { return (_has_bits_[0] & 0x00001000u) != 0; }
    inline bool field_64() const { return field_64_; }
    inline bool has_field_65() const { return (_has_bits_[0] & 0x00002000u) != 0; }
    inline bool field_65() const { return field_65_; }
    inline bool has_field_60() const { return (_has_bits_[0] & 0x00004000u) != 0; }
    inline ::google::protobuf::uint32 field_60() const { return field_60_; }
    inline bool has_field_68() const { return (_has_bits_[0] & 0x00008000u) != 0; }
    inline const ::google::protobuf::string& field_68() const { return *field_68_; }
    inline bool has_field_70() const { return (_has_bits_[0] & 0x00010000u) != 0; }
    inline const ::google::protobuf::string& field_70() const { return *field_70_; }
    inline bool has_field_66() const { return (_has_bits_[0] & 0x00020000u) != 0; }
    inline bool field_66() const { return field_66_; }
    inline bool has_field_78() const { return (_has_bits_[0] & 0x00040000u) != 0; }
    inline const Message_14117DF80_78& field_78() const { return field_78_ != NULL ? *field_78_ : *default_instance_->field_78_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_14117DF80* default_instance_;   // 0x0000000141E0F908
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::RepeatedPtrField< Message_14118FC60 > field_18_;   // 0x18
    ::google::protobuf::string* field_30_;   // 0x30
    ::google::protobuf::uint32 field_38_;   // 0x38
    ::google::protobuf::uint32 field_3c_;   // 0x3C
    ::google::protobuf::string* field_40_;   // 0x40
    ::google::protobuf::string* field_48_;   // 0x48
    bool field_50_;   // 0x50
    bool field_51_;   // 0x51
    bool field_52_;   // 0x52
    bool field_53_;   // 0x53
    ::google::protobuf::int32 field_54_;   // 0x54
    ::google::protobuf::string* field_58_;   // 0x58
    ::google::protobuf::uint32 field_60_;   // 0x60
    bool field_64_;   // 0x64
    bool field_65_;   // 0x65
    bool field_66_;   // 0x66
    ::google::protobuf::string* field_68_;   // 0x68
    ::google::protobuf::string* field_70_;   // 0x70
    Message_14117DF80_78* field_78_;   // 0x78
};

// 0x000000014117DBC0
::google::protobuf::uint8* Message_14117DF80::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // repeated .Message_14118FC60 field_18 = 3;
  for (int i = 0; i < this->field_18_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        3, this->field_18(i), target);
  }

  // optional fixed32 field_38 = 4;
  if (has_field_38()) {
    target = ::google::protobuf::internal::Inline_WriteFixed32ToArray(4, this->field_38(), target);
  }

  // optional string field_30 = 5;
  if (has_field_30()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(5, this->field_30(), target);
  }

  // optional uint32 field_3c = 6;
  if (has_field_3c()) {
    target = ::google::protobuf::internal::Inline_WriteUInt32ToArray(6, this->field_3c(), target);
  }

  // optional string field_40 = 7;
  if (has_field_40()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(7, this->field_40(), target);
  }

  // optional string field_48 = 8;
  if (has_field_48()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(8, this->field_48(), target);
  }

  // optional bool field_50 = 9;
  if (has_field_50()) {
    target = ::google::protobuf::internal::Inline_WriteBoolToArray(9, this->field_50(), target);
  }

  // optional bool field_51 = 10;
  if (has_field_51()) {
    target = ::google::protobuf::internal::Inline_WriteBoolToArray(10, this->field_51(), target);
  }

  // optional bool field_52 = 11;
  if (has_field_52()) {
    target = ::google::protobuf::internal::Inline_WriteBoolToArray(11, this->field_52(), target);
  }

  // optional int32 field_54 = 12;
  if (has_field_54()) {
    target = ::google::protobuf::internal::Inline_WriteInt32ToArray(12, this->field_54(), target);
  }

  // optional string field_58 = 13;
  if (has_field_58()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(13, this->field_58(), target);
  }

  // optional bool field_53 = 14;
  if (has_field_53()) {
    target = ::google::protobuf::internal::Inline_WriteBoolToArray(14, this->field_53(), target);
  }

  // optional bool field_64 = 15;
  if (has_field_64()) {
    target = ::google::protobuf::internal::Inline_WriteBoolToArray(15, this->field_64(), target);
  }

  // optional bool field_65 = 17;
  if (has_field_65()) {
    target = ::google::protobuf::internal::Inline_WriteBoolToArray(17, this->field_65(), target);
  }

  // optional uint32 field_60 = 18;
  if (has_field_60()) {
    target = ::google::protobuf::internal::Inline_WriteUInt32ToArray(18, this->field_60(), target);
  }

  // optional string field_68 = 19;
  if (has_field_68()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(19, this->field_68(), target);
  }

  // optional string field_70 = 20;
  if (has_field_70()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(20, this->field_70(), target);
  }

  // optional bool field_66 = 21;
  if (has_field_66()) {
    target = ::google::protobuf::internal::Inline_WriteBoolToArray(21, this->field_66(), target);
  }

  // optional .Message_14117DF80_78 field_78 = 22;
  if (has_field_78()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        22, this->field_78(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  return target;
}
