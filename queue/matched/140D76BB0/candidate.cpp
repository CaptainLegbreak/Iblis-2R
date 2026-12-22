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

class Message_140D776F0 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::string& field_18() const { return *field_18_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::string& field_20() const { return *field_20_; }
    inline bool has_field_28() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const ::google::protobuf::Message& field_28() const { return field_28_ != NULL ? *field_28_ : *default_instance_->field_28_; }
    inline bool has_field_30() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline const ::google::protobuf::Message& field_30() const { return field_30_ != NULL ? *field_30_ : *default_instance_->field_30_; }
    inline bool has_field_38() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline const ::google::protobuf::Message& field_38() const { return field_38_ != NULL ? *field_38_ : *default_instance_->field_38_; }
    inline bool has_field_40() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline const ::google::protobuf::Message& field_40() const { return field_40_ != NULL ? *field_40_ : *default_instance_->field_40_; }
    inline int field_48_size() const { return field_48_.size(); }
    inline const ::google::protobuf::Message& field_48(int index) const { return field_48_.Get(index); }
    inline bool has_field_60() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline const ::google::protobuf::Message& field_60() const { return field_60_ != NULL ? *field_60_ : *default_instance_->field_60_; }
    inline bool has_field_68() const { return (_has_bits_[0] & 0x00000100u) != 0; }
    inline const ::google::protobuf::Message& field_68() const { return field_68_ != NULL ? *field_68_ : *default_instance_->field_68_; }
    inline bool has_field_70() const { return (_has_bits_[0] & 0x00000200u) != 0; }
    inline const ::google::protobuf::Message& field_70() const { return field_70_ != NULL ? *field_70_ : *default_instance_->field_70_; }
    inline bool has_field_78() const { return (_has_bits_[0] & 0x00000400u) != 0; }
    inline const ::google::protobuf::Message& field_78() const { return field_78_ != NULL ? *field_78_ : *default_instance_->field_78_; }
    inline bool has_field_80() const { return (_has_bits_[0] & 0x00000800u) != 0; }
    inline const ::google::protobuf::Message& field_80() const { return field_80_ != NULL ? *field_80_ : *default_instance_->field_80_; }
    inline bool has_field_88() const { return (_has_bits_[0] & 0x00001000u) != 0; }
    inline const ::google::protobuf::Message& field_88() const { return field_88_ != NULL ? *field_88_ : *default_instance_->field_88_; }
    inline bool has_field_90() const { return (_has_bits_[0] & 0x00002000u) != 0; }
    inline const ::google::protobuf::Message& field_90() const { return field_90_ != NULL ? *field_90_ : *default_instance_->field_90_; }
    inline bool has_field_98() const { return (_has_bits_[0] & 0x00004000u) != 0; }
    inline const ::google::protobuf::Message& field_98() const { return field_98_ != NULL ? *field_98_ : *default_instance_->field_98_; }
    inline bool has_field_a0() const { return (_has_bits_[0] & 0x00008000u) != 0; }
    inline const ::google::protobuf::Message& field_a0() const { return field_a0_ != NULL ? *field_a0_ : *default_instance_->field_a0_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_140D776F0* default_instance_;   // 0x0000000141DEB8E0
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field_18_;   // 0x18
    ::google::protobuf::string* field_20_;   // 0x20
    ::google::protobuf::Message* field_28_;   // 0x28
    ::google::protobuf::Message* field_30_;   // 0x30
    ::google::protobuf::Message* field_38_;   // 0x38
    ::google::protobuf::Message* field_40_;   // 0x40
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::Message > field_48_;   // 0x48
    ::google::protobuf::Message* field_60_;   // 0x60
    ::google::protobuf::Message* field_68_;   // 0x68
    ::google::protobuf::Message* field_70_;   // 0x70
    ::google::protobuf::Message* field_78_;   // 0x78
    ::google::protobuf::Message* field_80_;   // 0x80
    ::google::protobuf::Message* field_88_;   // 0x88
    ::google::protobuf::Message* field_90_;   // 0x90
    ::google::protobuf::Message* field_98_;   // 0x98
    ::google::protobuf::Message* field_a0_;   // 0xA0
};

// 0x0000000140D76BB0
void Message_140D776F0::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // optional string field_18 = 1;
  if (has_field_18()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      1, this->field_18(), output);
  }

  // optional string field_20 = 2;
  if (has_field_20()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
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

  // optional message field_40 = 6;
  if (has_field_40()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      6, this->field_40(), output);
  }

  // repeated message field_48 = 7;
  for (int i = 0; i < this->field_48_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      7, this->field_48(i), output);
  }

  // optional message field_60 = 8;
  if (has_field_60()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      8, this->field_60(), output);
  }

  // optional message field_68 = 9;
  if (has_field_68()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      9, this->field_68(), output);
  }

  // optional message field_70 = 10;
  if (has_field_70()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      10, this->field_70(), output);
  }

  // optional message field_78 = 11;
  if (has_field_78()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      11, this->field_78(), output);
  }

  // optional message field_80 = 12;
  if (has_field_80()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      12, this->field_80(), output);
  }

  // optional message field_88 = 13;
  if (has_field_88()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      13, this->field_88(), output);
  }

  // optional message field_90 = 14;
  if (has_field_90()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      14, this->field_90(), output);
  }

  // optional message field_98 = 15;
  if (has_field_98()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      15, this->field_98(), output);
  }

  // optional message field_a0 = 16;
  if (has_field_a0()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      16, this->field_a0(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
}
