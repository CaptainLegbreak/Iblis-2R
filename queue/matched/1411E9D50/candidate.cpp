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

class Message_1411EA6C0 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::uint32 field_18() const { return field_18_; }
    inline bool has_field_1c() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint32 field_1c() const { return field_1c_; }
    inline bool has_field_28() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline ::google::protobuf::uint32 field_28() const { return field_28_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline ::google::protobuf::uint64 field_20() const { return field_20_; }
    inline bool has_field_2c() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline ::google::protobuf::uint32 field_2c() const { return field_2c_; }
    inline bool has_field_48() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline ::google::protobuf::uint32 field_48() const { return field_48_; }
    inline int field_30_size() const { return field_30_.size(); }
    inline const ::google::protobuf::Message& field_30(int index) const { return field_30_.Get(index); }
    inline bool has_field_50() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline ::google::protobuf::uint64 field_50() const { return field_50_; }
    inline bool has_field_4c() const { return (_has_bits_[0] & 0x00000100u) != 0; }
    inline bool field_4c() const { return field_4c_; }
    inline int field_58_size() const { return field_58_.size(); }
    inline const ::google::protobuf::Message& field_58(int index) const { return field_58_.Get(index); }
    inline bool has_field_a8() const { return (_has_bits_[0] & 0x00000400u) != 0; }
    inline ::google::protobuf::uint32 field_a8() const { return field_a8_; }
    inline bool has_field_70() const { return (_has_bits_[0] & 0x00000800u) != 0; }
    inline const ::google::protobuf::string& field_70() const { return *field_70_; }
    inline int field_78_size() const { return field_78_.size(); }
    inline const ::google::protobuf::Message& field_78(int index) const { return field_78_.Get(index); }
    inline int field_90_size() const { return field_90_.size(); }
    inline const ::google::protobuf::string& field_90(int index) const { return field_90_.Get(index); }
    inline bool has_field_b0() const { return (_has_bits_[0] & 0x00004000u) != 0; }
    inline const ::google::protobuf::string& field_b0() const { return *field_b0_; }
    inline bool has_field_b8() const { return (_has_bits_[0] & 0x00008000u) != 0; }
    inline const ::google::protobuf::string& field_b8() const { return *field_b8_; }
    inline bool has_field_ac() const { return (_has_bits_[0] & 0x00010000u) != 0; }
    inline ::google::protobuf::uint32 field_ac() const { return field_ac_; }
    inline bool has_field_c8() const { return (_has_bits_[0] & 0x00020000u) != 0; }
    inline ::google::protobuf::uint32 field_c8() const { return field_c8_; }
    inline bool has_field_c0() const { return (_has_bits_[0] & 0x00040000u) != 0; }
    inline const ::google::protobuf::string& field_c0() const { return *field_c0_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::uint32 field_18_;   // 0x18
    ::google::protobuf::uint32 field_1c_;   // 0x1C
    ::google::protobuf::uint64 field_20_;   // 0x20
    ::google::protobuf::uint32 field_28_;   // 0x28
    ::google::protobuf::uint32 field_2c_;   // 0x2C
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::Message > field_30_;   // 0x30
    ::google::protobuf::uint32 field_48_;   // 0x48
    bool field_4c_;   // 0x4C
    ::google::protobuf::uint64 field_50_;   // 0x50
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::Message > field_58_;   // 0x58
    ::google::protobuf::string* field_70_;   // 0x70
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::Message > field_78_;   // 0x78
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::string > field_90_;   // 0x90
    ::google::protobuf::uint32 field_a8_;   // 0xA8
    ::google::protobuf::uint32 field_ac_;   // 0xAC
    ::google::protobuf::string* field_b0_;   // 0xB0
    ::google::protobuf::string* field_b8_;   // 0xB8
    ::google::protobuf::string* field_c0_;   // 0xC0
    ::google::protobuf::uint32 field_c8_;   // 0xC8
};

// 0x00000001411E9D50
void Message_1411EA6C0::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // optional uint32 field_18 = 1;
  if (has_field_18()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      1, this->field_18(), output);
  }

  // optional uint32 field_1c = 2;
  if (has_field_1c()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      2, this->field_1c(), output);
  }

  // optional uint32 field_28 = 3;
  if (has_field_28()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      3, this->field_28(), output);
  }

  // optional uint64 field_20 = 4;
  if (has_field_20()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(
      4, this->field_20(), output);
  }

  // optional uint32 field_2c = 5;
  if (has_field_2c()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      5, this->field_2c(), output);
  }

  // optional uint32 field_48 = 6;
  if (has_field_48()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      6, this->field_48(), output);
  }

  // repeated message field_30 = 7;
  for (int i = 0; i < this->field_30_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      7, this->field_30(i), output);
  }

  // optional uint64 field_50 = 8;
  if (has_field_50()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(
      8, this->field_50(), output);
  }

  // optional bool field_4c = 9;
  if (has_field_4c()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      9, this->field_4c(), output);
  }

  // repeated message field_58 = 10;
  for (int i = 0; i < this->field_58_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      10, this->field_58(i), output);
  }

  // optional fixed32 field_a8 = 11;
  if (has_field_a8()) {
    ::google::protobuf::internal::Inline_WriteFixed32(
      11, this->field_a8(), output);
  }

  // optional string field_70 = 13;
  if (has_field_70()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      13, this->field_70(), output);
  }

  // repeated message field_78 = 14;
  for (int i = 0; i < this->field_78_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      14, this->field_78(i), output);
  }

  // repeated string field_90 = 15;
  for (int i = 0; i < this->field_90_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteString(
      15, this->field_90(i), output);
  }

  // optional bytes field_b0 = 16;
  if (has_field_b0()) {
    ::google::protobuf::internal::WireFormatLite::WriteBytesMaybeAliased(
      16, this->field_b0(), output);
  }

  // optional bytes field_b8 = 17;
  if (has_field_b8()) {
    ::google::protobuf::internal::WireFormatLite::WriteBytesMaybeAliased(
      17, this->field_b8(), output);
  }

  // optional uint32 field_ac = 18;
  if (has_field_ac()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      18, this->field_ac(), output);
  }

  // optional uint32 field_c8 = 19;
  if (has_field_c8()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      19, this->field_c8(), output);
  }

  // optional string field_c0 = 20;
  if (has_field_c0()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      20, this->field_c0(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
}
