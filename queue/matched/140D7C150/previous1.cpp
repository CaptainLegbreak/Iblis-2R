// A protobuf 2.6 generated message's SerializeWithCachedSizes as protoc 2.6.1 writes it (drafted by
// tools/pbserialize.py from the tags and writers of the original).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_lite_ltcg.h"
#include "google/protobuf/wire_format.h"

class Message_140D7CC10 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::Message& field_18() const { return field_18_ != NULL ? *field_18_ : *default_instance_->field_18_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::Message& field_20() const { return field_20_ != NULL ? *field_20_ : *default_instance_->field_20_; }
    inline bool has_field_28() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const ::google::protobuf::Message& field_28() const { return field_28_ != NULL ? *field_28_ : *default_instance_->field_28_; }
    inline bool has_field_30() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline const ::google::protobuf::Message& field_30() const { return field_30_ != NULL ? *field_30_ : *default_instance_->field_30_; }
    inline bool has_field_38() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline const ::google::protobuf::Message& field_38() const { return field_38_ != NULL ? *field_38_ : *default_instance_->field_38_; }
    inline bool has_field_40() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline bool field_40() const { return field_40_; }
    inline bool has_field_41() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline bool field_41() const { return field_41_; }
    inline bool has_field_42() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline bool field_42() const { return field_42_; }
    inline bool has_field_48() const { return (_has_bits_[0] & 0x00000100u) != 0; }
    inline ::google::protobuf::uint64 field_48() const { return field_48_; }
    inline bool has_field_44() const { return (_has_bits_[0] & 0x00000200u) != 0; }
    inline float field_44() const { return field_44_; }
    inline bool has_field_50() const { return (_has_bits_[0] & 0x00000400u) != 0; }
    inline float field_50() const { return field_50_; }
    inline bool has_field_54() const { return (_has_bits_[0] & 0x00000800u) != 0; }
    inline float field_54() const { return field_54_; }
    inline bool has_field_58() const { return (_has_bits_[0] & 0x00001000u) != 0; }
    inline float field_58() const { return field_58_; }
    inline bool has_field_5c() const { return (_has_bits_[0] & 0x00002000u) != 0; }
    inline float field_5c() const { return field_5c_; }
    inline bool has_field_60() const { return (_has_bits_[0] & 0x00004000u) != 0; }
    inline float field_60() const { return field_60_; }
    inline bool has_field_64() const { return (_has_bits_[0] & 0x00008000u) != 0; }
    inline float field_64() const { return field_64_; }
    inline bool has_field_68() const { return (_has_bits_[0] & 0x00010000u) != 0; }
    inline float field_68() const { return field_68_; }
    inline bool has_field_6c() const { return (_has_bits_[0] & 0x00020000u) != 0; }
    inline float field_6c() const { return field_6c_; }
    inline bool has_field_70() const { return (_has_bits_[0] & 0x00040000u) != 0; }
    inline ::google::protobuf::uint64 field_70() const { return field_70_; }
    inline bool has_field_78() const { return (_has_bits_[0] & 0x00080000u) != 0; }
    inline ::google::protobuf::uint64 field_78() const { return field_78_; }
    inline bool has_field_80() const { return (_has_bits_[0] & 0x00100000u) != 0; }
    inline ::google::protobuf::uint64 field_80() const { return field_80_; }
    inline bool has_field_88() const { return (_has_bits_[0] & 0x00200000u) != 0; }
    inline ::google::protobuf::uint64 field_88() const { return field_88_; }
    inline bool has_field_90() const { return (_has_bits_[0] & 0x00400000u) != 0; }
    inline ::google::protobuf::uint64 field_90() const { return field_90_; }
    inline bool has_field_98() const { return (_has_bits_[0] & 0x00800000u) != 0; }
    inline ::google::protobuf::uint32 field_98() const { return field_98_; }
    inline bool has_field_9c() const { return (_has_bits_[0] & 0x01000000u) != 0; }
    inline ::google::protobuf::uint32 field_9c() const { return field_9c_; }
    inline bool has_field_a0() const { return (_has_bits_[0] & 0x02000000u) != 0; }
    inline float field_a0() const { return field_a0_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_140D7CC10* default_instance_;   // 0x0000000141DEB8F8
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::Message* field_18_;   // 0x18
    ::google::protobuf::Message* field_20_;   // 0x20
    ::google::protobuf::Message* field_28_;   // 0x28
    ::google::protobuf::Message* field_30_;   // 0x30
    ::google::protobuf::Message* field_38_;   // 0x38
    bool field_40_;   // 0x40
    bool field_41_;   // 0x41
    bool field_42_;   // 0x42
    float field_44_;   // 0x44
    ::google::protobuf::uint64 field_48_;   // 0x48
    float field_50_;   // 0x50
    float field_54_;   // 0x54
    float field_58_;   // 0x58
    float field_5c_;   // 0x5C
    float field_60_;   // 0x60
    float field_64_;   // 0x64
    float field_68_;   // 0x68
    float field_6c_;   // 0x6C
    ::google::protobuf::uint64 field_70_;   // 0x70
    ::google::protobuf::uint64 field_78_;   // 0x78
    ::google::protobuf::uint64 field_80_;   // 0x80
    ::google::protobuf::uint64 field_88_;   // 0x88
    ::google::protobuf::uint64 field_90_;   // 0x90
    ::google::protobuf::uint32 field_98_;   // 0x98
    ::google::protobuf::uint32 field_9c_;   // 0x9C
    float field_a0_;   // 0xA0
};

// 0x0000000140D7C150
void Message_140D7CC10::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // optional message field_18 = 1;
  if (has_field_18()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->field_18(), output);
  }

  // optional message field_20 = 2;
  if (has_field_20()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      2, this->field_20(), output);
  }

  // optional message field_28 = 3;
  if (has_field_28()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      3, this->field_28(), output);
  }

  // optional message field_30 = 4;
  if (has_field_30()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      4, this->field_30(), output);
  }

  // optional message field_38 = 5;
  if (has_field_38()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      5, this->field_38(), output);
  }

  // optional bool field_40 = 6;
  if (has_field_40()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      6, this->field_40(), output);
  }

  // optional bool field_41 = 7;
  if (has_field_41()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      7, this->field_41(), output);
  }

  // optional bool field_42 = 8;
  if (has_field_42()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      8, this->field_42(), output);
  }

  // optional uint64 field_48 = 9;
  if (has_field_48()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(
      9, this->field_48(), output);
  }

  // optional float field_44 = 10;
  if (has_field_44()) {
    ::google::protobuf::internal::WireFormatLite::WriteFloat(
      10, this->field_44(), output);
  }

  // optional float field_50 = 11;
  if (has_field_50()) {
    ::google::protobuf::internal::WireFormatLite::WriteFloat(
      11, this->field_50(), output);
  }

  // optional float field_54 = 12;
  if (has_field_54()) {
    ::google::protobuf::internal::WireFormatLite::WriteFloat(
      12, this->field_54(), output);
  }

  // optional float field_58 = 13;
  if (has_field_58()) {
    ::google::protobuf::internal::WireFormatLite::WriteFloat(
      13, this->field_58(), output);
  }

  // optional float field_5c = 14;
  if (has_field_5c()) {
    ::google::protobuf::internal::WireFormatLite::WriteFloat(
      14, this->field_5c(), output);
  }

  // optional float field_60 = 15;
  if (has_field_60()) {
    ::google::protobuf::internal::WireFormatLite::WriteFloat(
      15, this->field_60(), output);
  }

  // optional float field_64 = 16;
  if (has_field_64()) {
    ::google::protobuf::internal::WireFormatLite::WriteFloat(
      16, this->field_64(), output);
  }

  // optional float field_68 = 17;
  if (has_field_68()) {
    ::google::protobuf::internal::WireFormatLite::WriteFloat(
      17, this->field_68(), output);
  }

  // optional float field_6c = 18;
  if (has_field_6c()) {
    ::google::protobuf::internal::WireFormatLite::WriteFloat(
      18, this->field_6c(), output);
  }

  // optional uint64 field_70 = 19;
  if (has_field_70()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(
      19, this->field_70(), output);
  }

  // optional uint64 field_78 = 20;
  if (has_field_78()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(
      20, this->field_78(), output);
  }

  // optional uint64 field_80 = 21;
  if (has_field_80()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(
      21, this->field_80(), output);
  }

  // optional uint64 field_88 = 22;
  if (has_field_88()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(
      22, this->field_88(), output);
  }

  // optional uint64 field_90 = 23;
  if (has_field_90()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(
      23, this->field_90(), output);
  }

  // optional uint32 field_98 = 24;
  if (has_field_98()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      24, this->field_98(), output);
  }

  // optional uint32 field_9c = 25;
  if (has_field_9c()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      25, this->field_9c(), output);
  }

  // optional float field_a0 = 26;
  if (has_field_a0()) {
    ::google::protobuf::internal::WireFormatLite::WriteFloat(
      26, this->field_a0(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
}
