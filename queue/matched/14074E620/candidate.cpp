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

class Object_14074D530 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::uint32 field_18() const { return field_18_; }
    inline bool has_field_1c() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint32 field_1c() const { return field_1c_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline ::google::protobuf::uint32 field_20() const { return field_20_; }
    inline bool has_field_24() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline ::google::protobuf::uint32 field_24() const { return field_24_; }
    inline bool has_field_28() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline ::google::protobuf::uint32 field_28() const { return field_28_; }
    inline bool has_field_3c() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline bool field_3c() const { return field_3c_; }
    inline bool has_field_3d() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline bool field_3d() const { return field_3d_; }
    inline bool has_field_2c() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline ::google::protobuf::int32 field_2c() const { return field_2c_; }
    inline bool has_field_30() const { return (_has_bits_[0] & 0x00000100u) != 0; }
    inline ::google::protobuf::int32 field_30() const { return field_30_; }
    inline bool has_field_34() const { return (_has_bits_[0] & 0x00000200u) != 0; }
    inline ::google::protobuf::int32 field_34() const { return field_34_; }
    inline bool has_field_3e() const { return (_has_bits_[0] & 0x00000400u) != 0; }
    inline bool field_3e() const { return field_3e_; }
    inline bool has_field_38() const { return (_has_bits_[0] & 0x00000800u) != 0; }
    inline ::google::protobuf::uint32 field_38() const { return field_38_; }
    inline bool has_field_40() const { return (_has_bits_[0] & 0x00001000u) != 0; }
    inline ::google::protobuf::uint32 field_40() const { return field_40_; }
    inline bool has_field_44() const { return (_has_bits_[0] & 0x00002000u) != 0; }
    inline ::google::protobuf::uint32 field_44() const { return field_44_; }
    inline bool has_field_48() const { return (_has_bits_[0] & 0x00004000u) != 0; }
    inline ::google::protobuf::uint32 field_48() const { return field_48_; }
    inline bool has_field_4c() const { return (_has_bits_[0] & 0x00008000u) != 0; }
    inline ::google::protobuf::uint32 field_4c() const { return field_4c_; }
    inline bool has_field_50() const { return (_has_bits_[0] & 0x00010000u) != 0; }
    inline ::google::protobuf::uint32 field_50() const { return field_50_; }
    inline bool has_field_54() const { return (_has_bits_[0] & 0x00020000u) != 0; }
    inline ::google::protobuf::uint32 field_54() const { return field_54_; }
    inline bool has_field_58() const { return (_has_bits_[0] & 0x00040000u) != 0; }
    inline ::google::protobuf::uint32 field_58() const { return field_58_; }
    inline bool has_field_5c() const { return (_has_bits_[0] & 0x00080000u) != 0; }
    inline ::google::protobuf::uint32 field_5c() const { return field_5c_; }
    inline bool has_field_60() const { return (_has_bits_[0] & 0x00100000u) != 0; }
    inline ::google::protobuf::uint32 field_60() const { return field_60_; }
    inline bool has_field_64() const { return (_has_bits_[0] & 0x00200000u) != 0; }
    inline ::google::protobuf::uint32 field_64() const { return field_64_; }
    inline bool has_field_68() const { return (_has_bits_[0] & 0x00400000u) != 0; }
    inline ::google::protobuf::int32 field_68() const { return field_68_; }
    inline bool has_field_3f() const { return (_has_bits_[0] & 0x00800000u) != 0; }
    inline bool field_3f() const { return field_3f_; }
    inline bool has_field_6c() const { return (_has_bits_[0] & 0x01000000u) != 0; }
    inline ::google::protobuf::uint32 field_6c() const { return field_6c_; }
    inline bool has_field_70() const { return (_has_bits_[0] & 0x02000000u) != 0; }
    inline ::google::protobuf::uint32 field_70() const { return field_70_; }
    inline bool has_field_74() const { return (_has_bits_[0] & 0x04000000u) != 0; }
    inline ::google::protobuf::uint32 field_74() const { return field_74_; }
    inline bool has_field_78() const { return (_has_bits_[0] & 0x08000000u) != 0; }
    inline ::google::protobuf::uint32 field_78() const { return field_78_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::uint32 field_18_;   // 0x18
    ::google::protobuf::uint32 field_1c_;   // 0x1C
    ::google::protobuf::uint32 field_20_;   // 0x20
    ::google::protobuf::uint32 field_24_;   // 0x24
    ::google::protobuf::uint32 field_28_;   // 0x28
    ::google::protobuf::int32 field_2c_;   // 0x2C
    ::google::protobuf::int32 field_30_;   // 0x30
    ::google::protobuf::int32 field_34_;   // 0x34
    ::google::protobuf::uint32 field_38_;   // 0x38
    bool field_3c_;   // 0x3C
    bool field_3d_;   // 0x3D
    bool field_3e_;   // 0x3E
    bool field_3f_;   // 0x3F
    ::google::protobuf::uint32 field_40_;   // 0x40
    ::google::protobuf::uint32 field_44_;   // 0x44
    ::google::protobuf::uint32 field_48_;   // 0x48
    ::google::protobuf::uint32 field_4c_;   // 0x4C
    ::google::protobuf::uint32 field_50_;   // 0x50
    ::google::protobuf::uint32 field_54_;   // 0x54
    ::google::protobuf::uint32 field_58_;   // 0x58
    ::google::protobuf::uint32 field_5c_;   // 0x5C
    ::google::protobuf::uint32 field_60_;   // 0x60
    ::google::protobuf::uint32 field_64_;   // 0x64
    ::google::protobuf::int32 field_68_;   // 0x68
    ::google::protobuf::uint32 field_6c_;   // 0x6C
    ::google::protobuf::uint32 field_70_;   // 0x70
    ::google::protobuf::uint32 field_74_;   // 0x74
    ::google::protobuf::uint32 field_78_;   // 0x78
};

// 0x000000014074E620
::google::protobuf::uint8* Object_14074D530::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // optional uint32 field_18 = 1;
  if (has_field_18()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(1, this->field_18(), target);
  }

  // optional uint32 field_1c = 2;
  if (has_field_1c()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(2, this->field_1c(), target);
  }

  // optional uint32 field_20 = 3;
  if (has_field_20()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(3, this->field_20(), target);
  }

  // optional uint32 field_24 = 4;
  if (has_field_24()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(4, this->field_24(), target);
  }

  // optional uint32 field_28 = 5;
  if (has_field_28()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(5, this->field_28(), target);
  }

  // optional bool field_3c = 6;
  if (has_field_3c()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(6, this->field_3c(), target);
  }

  // optional bool field_3d = 7;
  if (has_field_3d()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(7, this->field_3d(), target);
  }

  // optional int32 field_2c = 8;
  if (has_field_2c()) {
    target = ::google::protobuf::internal::Inline_WriteInt32ToArray(8, this->field_2c(), target);
  }

  // optional int32 field_30 = 9;
  if (has_field_30()) {
    target = ::google::protobuf::internal::Inline_WriteInt32ToArray(9, this->field_30(), target);
  }

  // optional int32 field_34 = 10;
  if (has_field_34()) {
    target = ::google::protobuf::internal::Inline_WriteInt32ToArray(10, this->field_34(), target);
  }

  // optional bool field_3e = 11;
  if (has_field_3e()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(11, this->field_3e(), target);
  }

  // optional uint32 field_38 = 12;
  if (has_field_38()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(12, this->field_38(), target);
  }

  // optional uint32 field_40 = 13;
  if (has_field_40()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(13, this->field_40(), target);
  }

  // optional uint32 field_44 = 14;
  if (has_field_44()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(14, this->field_44(), target);
  }

  // optional uint32 field_48 = 15;
  if (has_field_48()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(15, this->field_48(), target);
  }

  // optional uint32 field_4c = 16;
  if (has_field_4c()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(16, this->field_4c(), target);
  }

  // optional uint32 field_50 = 17;
  if (has_field_50()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(17, this->field_50(), target);
  }

  // optional uint32 field_54 = 18;
  if (has_field_54()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(18, this->field_54(), target);
  }

  // optional uint32 field_58 = 19;
  if (has_field_58()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(19, this->field_58(), target);
  }

  // optional uint32 field_5c = 20;
  if (has_field_5c()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(20, this->field_5c(), target);
  }

  // optional uint32 field_60 = 21;
  if (has_field_60()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(21, this->field_60(), target);
  }

  // optional uint32 field_64 = 22;
  if (has_field_64()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(22, this->field_64(), target);
  }

  // optional int32 field_68 = 23;
  if (has_field_68()) {
    target = ::google::protobuf::internal::Inline_WriteInt32ToArray(23, this->field_68(), target);
  }

  // optional bool field_3f = 24;
  if (has_field_3f()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(24, this->field_3f(), target);
  }

  // optional uint32 field_6c = 25;
  if (has_field_6c()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(25, this->field_6c(), target);
  }

  // optional uint32 field_70 = 26;
  if (has_field_70()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(26, this->field_70(), target);
  }

  // optional uint32 field_74 = 27;
  if (has_field_74()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(27, this->field_74(), target);
  }

  // optional uint32 field_78 = 28;
  if (has_field_78()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(28, this->field_78(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  return target;
}
