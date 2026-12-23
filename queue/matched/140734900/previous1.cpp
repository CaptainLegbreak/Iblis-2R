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

class Message_140734E60 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::int32 field_18() const { return field_18_; }
    inline bool has_field_1c() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::int32 field_1c() const { return field_1c_; }
    inline int field_20_size() const { return field_20_.size(); }
    inline ::google::protobuf::int32 field_20(int index) const { return field_20_.Get(index); }
    inline bool has_field_30() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline ::google::protobuf::int32 field_30() const { return field_30_; }
    inline bool has_field_34() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline ::google::protobuf::uint32 field_34() const { return field_34_; }
    inline bool has_field_38() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline const ::google::protobuf::string& field_38() const { return *field_38_; }
    inline bool has_field_40() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline ::google::protobuf::uint32 field_40() const { return field_40_; }
    inline bool has_field_44() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline ::google::protobuf::uint32 field_44() const { return field_44_; }
    inline bool has_field_68() const { return (_has_bits_[0] & 0x00000100u) != 0; }
    inline ::google::protobuf::uint32 field_68() const { return field_68_; }
    inline int field_48_size() const { return field_48_.size(); }
    inline ::google::protobuf::uint32 field_48(int index) const { return field_48_.Get(index); }
    inline int field_58_size() const { return field_58_.size(); }
    inline ::google::protobuf::uint32 field_58(int index) const { return field_58_.Get(index); }
    inline bool has_field_6c() const { return (_has_bits_[0] & 0x00000800u) != 0; }
    inline bool field_6c() const { return field_6c_; }
    inline bool has_field_6d() const { return (_has_bits_[0] & 0x00001000u) != 0; }
    inline bool field_6d() const { return field_6d_; }
    inline bool has_field_6e() const { return (_has_bits_[0] & 0x00002000u) != 0; }
    inline bool field_6e() const { return field_6e_; }
    inline bool has_field_6f() const { return (_has_bits_[0] & 0x00004000u) != 0; }
    inline bool field_6f() const { return field_6f_; }
    inline bool has_field_74() const { return (_has_bits_[0] & 0x00008000u) != 0; }
    inline bool field_74() const { return field_74_; }
    inline bool has_field_70() const { return (_has_bits_[0] & 0x00010000u) != 0; }
    inline ::google::protobuf::int32 field_70() const { return field_70_; }
    inline bool has_field_75() const { return (_has_bits_[0] & 0x00020000u) != 0; }
    inline bool field_75() const { return field_75_; }
    inline bool has_field_76() const { return (_has_bits_[0] & 0x00040000u) != 0; }
    inline bool field_76() const { return field_76_; }
    inline bool has_field_77() const { return (_has_bits_[0] & 0x00080000u) != 0; }
    inline bool field_77() const { return field_77_; }
    inline bool has_field_78() const { return (_has_bits_[0] & 0x00100000u) != 0; }
    inline ::google::protobuf::int32 field_78() const { return field_78_; }
    inline bool has_field_7c() const { return (_has_bits_[0] & 0x00200000u) != 0; }
    inline ::google::protobuf::int32 field_7c() const { return field_7c_; }
    inline bool has_field_80() const { return (_has_bits_[0] & 0x00400000u) != 0; }
    inline ::google::protobuf::int32 field_80() const { return field_80_; }
    inline bool has_field_84() const { return (_has_bits_[0] & 0x00800000u) != 0; }
    inline ::google::protobuf::uint32 field_84() const { return field_84_; }
    inline bool has_field_88() const { return (_has_bits_[0] & 0x01000000u) != 0; }
    inline ::google::protobuf::uint32 field_88() const { return field_88_; }
    inline bool has_field_8c() const { return (_has_bits_[0] & 0x02000000u) != 0; }
    inline ::google::protobuf::int32 field_8c() const { return field_8c_; }
    inline bool has_field_90() const { return (_has_bits_[0] & 0x04000000u) != 0; }
    inline ::google::protobuf::int32 field_90() const { return field_90_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::int32 field_18_;   // 0x18
    ::google::protobuf::int32 field_1c_;   // 0x1C
    ::google::protobuf::RepeatedField< ::google::protobuf::int32 > field_20_;   // 0x20
    ::google::protobuf::int32 field_30_;   // 0x30
    ::google::protobuf::uint32 field_34_;   // 0x34
    ::google::protobuf::string* field_38_;   // 0x38
    ::google::protobuf::uint32 field_40_;   // 0x40
    ::google::protobuf::uint32 field_44_;   // 0x44
    ::google::protobuf::RepeatedField< ::google::protobuf::uint32 > field_48_;   // 0x48
    ::google::protobuf::RepeatedField< ::google::protobuf::uint32 > field_58_;   // 0x58
    ::google::protobuf::uint32 field_68_;   // 0x68
    bool field_6c_;   // 0x6C
    bool field_6d_;   // 0x6D
    bool field_6e_;   // 0x6E
    bool field_6f_;   // 0x6F
    ::google::protobuf::int32 field_70_;   // 0x70
    bool field_74_;   // 0x74
    bool field_75_;   // 0x75
    bool field_76_;   // 0x76
    bool field_77_;   // 0x77
    ::google::protobuf::int32 field_78_;   // 0x78
    ::google::protobuf::int32 field_7c_;   // 0x7C
    ::google::protobuf::int32 field_80_;   // 0x80
    ::google::protobuf::uint32 field_84_;   // 0x84
    ::google::protobuf::uint32 field_88_;   // 0x88
    ::google::protobuf::int32 field_8c_;   // 0x8C
    ::google::protobuf::int32 field_90_;   // 0x90
};

// 0x0000000140734900
::google::protobuf::uint8* Message_140734E60::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // optional int32 field_18 = 1;
  if (has_field_18()) {
    target = ::google::protobuf::internal::Inline_WriteInt32ToArray(1, this->field_18(), target);
  }

  // optional int32 field_1c = 2;
  if (has_field_1c()) {
    target = ::google::protobuf::internal::Inline_WriteInt32ToArray(2, this->field_1c(), target);
  }

  // repeated int32 field_20 = 3;
  for (int i = 0; i < this->field_20_size(); i++) {
    target = ::google::protobuf::internal::Inline_WriteInt32ToArray(3, this->field_20(i), target);
  }

  // optional int32 field_30 = 4;
  if (has_field_30()) {
    target = ::google::protobuf::internal::Inline_WriteInt32ToArray(4, this->field_30(), target);
  }

  // optional uint32 field_34 = 5;
  if (has_field_34()) {
    target = ::google::protobuf::internal::Inline_WriteUInt32ToArray(5, this->field_34(), target);
  }

  // optional string field_38 = 6;
  if (has_field_38()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(6, this->field_38(), target);
  }

  // optional uint32 field_40 = 7;
  if (has_field_40()) {
    target = ::google::protobuf::internal::Inline_WriteUInt32ToArray(7, this->field_40(), target);
  }

  // optional uint32 field_44 = 8;
  if (has_field_44()) {
    target = ::google::protobuf::internal::Inline_WriteUInt32ToArray(8, this->field_44(), target);
  }

  // optional uint32 field_68 = 9;
  if (has_field_68()) {
    target = ::google::protobuf::internal::Inline_WriteUInt32ToArray(9, this->field_68(), target);
  }

  // repeated uint32 field_48 = 10;
  for (int i = 0; i < this->field_48_size(); i++) {
    target = ::google::protobuf::internal::Inline_WriteUInt32ToArray(10, this->field_48(i), target);
  }

  // repeated uint32 field_58 = 11;
  for (int i = 0; i < this->field_58_size(); i++) {
    target = ::google::protobuf::internal::Inline_WriteUInt32ToArray(11, this->field_58(i), target);
  }

  // optional bool field_6c = 12;
  if (has_field_6c()) {
    target = ::google::protobuf::internal::Inline_WriteBoolToArray(12, this->field_6c(), target);
  }

  // optional bool field_6d = 13;
  if (has_field_6d()) {
    target = ::google::protobuf::internal::Inline_WriteBoolToArray(13, this->field_6d(), target);
  }

  // optional bool field_6e = 14;
  if (has_field_6e()) {
    target = ::google::protobuf::internal::Inline_WriteBoolToArray(14, this->field_6e(), target);
  }

  // optional bool field_6f = 15;
  if (has_field_6f()) {
    target = ::google::protobuf::internal::Inline_WriteBoolToArray(15, this->field_6f(), target);
  }

  // optional bool field_74 = 16;
  if (has_field_74()) {
    target = ::google::protobuf::internal::Inline_WriteBoolToArray(16, this->field_74(), target);
  }

  // optional int32 field_70 = 17;
  if (has_field_70()) {
    target = ::google::protobuf::internal::Inline_WriteInt32ToArray(17, this->field_70(), target);
  }

  // optional bool field_75 = 18;
  if (has_field_75()) {
    target = ::google::protobuf::internal::Inline_WriteBoolToArray(18, this->field_75(), target);
  }

  // optional bool field_76 = 19;
  if (has_field_76()) {
    target = ::google::protobuf::internal::Inline_WriteBoolToArray(19, this->field_76(), target);
  }

  // optional bool field_77 = 20;
  if (has_field_77()) {
    target = ::google::protobuf::internal::Inline_WriteBoolToArray(20, this->field_77(), target);
  }

  // optional int32 field_78 = 21;
  if (has_field_78()) {
    target = ::google::protobuf::internal::Inline_WriteInt32ToArray(21, this->field_78(), target);
  }

  // optional int32 field_7c = 22;
  if (has_field_7c()) {
    target = ::google::protobuf::internal::Inline_WriteInt32ToArray(22, this->field_7c(), target);
  }

  // optional int32 field_80 = 23;
  if (has_field_80()) {
    target = ::google::protobuf::internal::Inline_WriteInt32ToArray(23, this->field_80(), target);
  }

  // optional uint32 field_84 = 24;
  if (has_field_84()) {
    target = ::google::protobuf::internal::Inline_WriteUInt32ToArray(24, this->field_84(), target);
  }

  // optional uint32 field_88 = 25;
  if (has_field_88()) {
    target = ::google::protobuf::internal::Inline_WriteUInt32ToArray(25, this->field_88(), target);
  }

  // optional int32 field_8c = 26;
  if (has_field_8c()) {
    target = ::google::protobuf::internal::Inline_WriteInt32ToArray(26, this->field_8c(), target);
  }

  // optional int32 field_90 = 27;
  if (has_field_90()) {
    target = ::google::protobuf::internal::Inline_WriteInt32ToArray(27, this->field_90(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  return target;
}
