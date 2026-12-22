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

class Message_141291C10 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::Message& field_18() const { return field_18_ != NULL ? *field_18_ : *default_instance_->field_18_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline bool field_20() const { return field_20_; }
    inline bool has_case3() const { return union_28_case_ == 3; }
    inline const ::google::protobuf::Message& case3() const { return *union_28_.case3_; }
    inline bool has_case4() const { return union_28_case_ == 4; }
    inline const ::google::protobuf::Message& case4() const { return *union_28_.case4_; }
    inline bool has_case5() const { return union_28_case_ == 5; }
    inline const ::google::protobuf::Message& case5() const { return *union_28_.case5_; }
    inline bool has_case6() const { return union_28_case_ == 6; }
    inline const ::google::protobuf::Message& case6() const { return *union_28_.case6_; }
    inline bool has_case7() const { return union_28_case_ == 7; }
    inline const ::google::protobuf::Message& case7() const { return *union_28_.case7_; }
    inline bool has_case8() const { return union_28_case_ == 8; }
    inline const ::google::protobuf::Message& case8() const { return *union_28_.case8_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_141291C10* default_instance_;   // 0x0000000141E103A0
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::Message* field_18_;   // 0x18
    bool field_20_;   // 0x20
    union { ::google::protobuf::Message* case3_; ::google::protobuf::Message* case4_; ::google::protobuf::Message* case5_; ::google::protobuf::Message* case6_; ::google::protobuf::Message* case7_; ::google::protobuf::Message* case8_; } union_28_;   // 0x28
    ::google::protobuf::uint32 union_28_case_;   // 0x30
};

// 0x0000000141291790
void Message_141291C10::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // optional message field_18 = 1;
  if (has_field_18()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->field_18(), output);
  }

  // optional bool field_20 = 2;
  if (has_field_20()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      2, this->field_20(), output);
  }

  // optional message case3 = 3;
  if (has_case3()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      3, this->case3(), output);
  }

  // optional message case4 = 4;
  if (has_case4()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      4, this->case4(), output);
  }

  // optional message case5 = 5;
  if (has_case5()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      5, this->case5(), output);
  }

  // optional message case6 = 6;
  if (has_case6()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      6, this->case6(), output);
  }

  // optional message case7 = 7;
  if (has_case7()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      7, this->case7(), output);
  }

  // optional message case8 = 8;
  if (has_case8()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      8, this->case8(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
}
