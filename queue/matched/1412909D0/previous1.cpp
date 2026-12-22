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

class Message_141290F00 : public ::google::protobuf::Message
{
public:
    inline bool has_case1() const { return union_18_case_ == 1; }
    inline const ::google::protobuf::Message& case1() const { return *union_18_.case1_; }
    inline bool has_case2() const { return union_18_case_ == 2; }
    inline const ::google::protobuf::Message& case2() const { return *union_18_.case2_; }
    inline bool has_case3() const { return union_18_case_ == 3; }
    inline const ::google::protobuf::Message& case3() const { return *union_18_.case3_; }
    inline bool has_case4() const { return union_18_case_ == 4; }
    inline const ::google::protobuf::Message& case4() const { return *union_18_.case4_; }
    inline bool has_case5() const { return union_18_case_ == 5; }
    inline const ::google::protobuf::Message& case5() const { return *union_18_.case5_; }
    inline bool has_case6() const { return union_18_case_ == 6; }
    inline const ::google::protobuf::Message& case6() const { return *union_18_.case6_; }
    inline bool has_case7() const { return union_18_case_ == 7; }
    inline const ::google::protobuf::Message& case7() const { return *union_18_.case7_; }
    inline bool has_case8() const { return union_18_case_ == 8; }
    inline const ::google::protobuf::Message& case8() const { return *union_18_.case8_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    union { ::google::protobuf::Message* case1_; ::google::protobuf::Message* case2_; ::google::protobuf::Message* case3_; ::google::protobuf::Message* case4_; ::google::protobuf::Message* case5_; ::google::protobuf::Message* case6_; ::google::protobuf::Message* case7_; ::google::protobuf::Message* case8_; } union_18_;   // 0x18
    ::google::protobuf::uint32 union_18_case_;   // 0x20
};

// 0x00000001412909D0
void Message_141290F00::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // optional message case1 = 1;
  if (has_case1()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->case1(), output);
  }

  // optional message case2 = 2;
  if (has_case2()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      2, this->case2(), output);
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
