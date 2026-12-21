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

class Message_14071C020 : public ::google::protobuf::Message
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
    inline const ::google::protobuf::Message& field_40() const { return field_40_ != NULL ? *field_40_ : *default_instance_->field_40_; }
    inline bool has_field_48() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline const ::google::protobuf::Message& field_48() const { return field_48_ != NULL ? *field_48_ : *default_instance_->field_48_; }
    inline bool has_field_50() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline const ::google::protobuf::Message& field_50() const { return field_50_ != NULL ? *field_50_ : *default_instance_->field_50_; }
    inline bool has_field_58() const { return (_has_bits_[0] & 0x00000100u) != 0; }
    inline const ::google::protobuf::Message& field_58() const { return field_58_ != NULL ? *field_58_ : *default_instance_->field_58_; }
    inline bool has_field_60() const { return (_has_bits_[0] & 0x00000200u) != 0; }
    inline const ::google::protobuf::Message& field_60() const { return field_60_ != NULL ? *field_60_ : *default_instance_->field_60_; }
    inline bool has_field_68() const { return (_has_bits_[0] & 0x00000400u) != 0; }
    inline const ::google::protobuf::Message& field_68() const { return field_68_ != NULL ? *field_68_ : *default_instance_->field_68_; }
    inline bool has_field_70() const { return (_has_bits_[0] & 0x00000800u) != 0; }
    inline const ::google::protobuf::Message& field_70() const { return field_70_ != NULL ? *field_70_ : *default_instance_->field_70_; }
    inline bool has_field_78() const { return (_has_bits_[0] & 0x00001000u) != 0; }
    inline const ::google::protobuf::Message& field_78() const { return field_78_ != NULL ? *field_78_ : *default_instance_->field_78_; }
    inline bool has_field_80() const { return (_has_bits_[0] & 0x00002000u) != 0; }
    inline ::google::protobuf::uint32 field_80() const { return field_80_; }
    inline bool has_field_84() const { return (_has_bits_[0] & 0x00004000u) != 0; }
    inline ::google::protobuf::uint32 field_84() const { return field_84_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_14071C020* default_instance_;   // 0x0000000141DDCD38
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
    ::google::protobuf::Message* field_40_;   // 0x40
    ::google::protobuf::Message* field_48_;   // 0x48
    ::google::protobuf::Message* field_50_;   // 0x50
    ::google::protobuf::Message* field_58_;   // 0x58
    ::google::protobuf::Message* field_60_;   // 0x60
    ::google::protobuf::Message* field_68_;   // 0x68
    ::google::protobuf::Message* field_70_;   // 0x70
    ::google::protobuf::Message* field_78_;   // 0x78
    ::google::protobuf::uint32 field_80_;   // 0x80
    ::google::protobuf::uint32 field_84_;   // 0x84
};

// 0x000000014071B600
void Message_14071C020::SerializeWithCachedSizes(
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

  // optional message field_40 = 6;
  if (has_field_40()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      6, this->field_40(), output);
  }

  // optional message field_48 = 7;
  if (has_field_48()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      7, this->field_48(), output);
  }

  // optional message field_50 = 8;
  if (has_field_50()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      8, this->field_50(), output);
  }

  // optional message field_58 = 9;
  if (has_field_58()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      9, this->field_58(), output);
  }

  // optional message field_60 = 10;
  if (has_field_60()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      10, this->field_60(), output);
  }

  // optional message field_68 = 11;
  if (has_field_68()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      11, this->field_68(), output);
  }

  // optional message field_70 = 12;
  if (has_field_70()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      12, this->field_70(), output);
  }

  // optional message field_78 = 13;
  if (has_field_78()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      13, this->field_78(), output);
  }

  // optional uint32 field_80 = 14;
  if (has_field_80()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      14, this->field_80(), output);
  }

  // optional uint32 field_84 = 15;
  if (has_field_84()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      15, this->field_84(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
}
