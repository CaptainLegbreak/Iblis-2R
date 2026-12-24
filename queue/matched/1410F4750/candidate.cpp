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

class Message_1410F4C10 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::uint32 field_18() const { return field_18_; }
    inline bool has_field_1c() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint32 field_1c() const { return field_1c_; }
    inline bool has_field_50() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline ::google::protobuf::uint32 field_50() const { return field_50_; }
    inline int field_20_size() const { return field_20_.size(); }
    inline const ::google::protobuf::Message& field_20(int index) const { return field_20_.Get(index); }
    inline int field_38_size() const { return field_38_.size(); }
    inline const ::google::protobuf::Message& field_38(int index) const { return field_38_.Get(index); }
    inline int field_58_size() const { return field_58_.size(); }
    inline const ::google::protobuf::Message& field_58(int index) const { return field_58_.Get(index); }
    inline bool has_field_54() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline ::google::protobuf::uint32 field_54() const { return field_54_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::uint32 field_18_;   // 0x18
    ::google::protobuf::uint32 field_1c_;   // 0x1C
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::Message > field_20_;   // 0x20
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::Message > field_38_;   // 0x38
    ::google::protobuf::uint32 field_50_;   // 0x50
    ::google::protobuf::uint32 field_54_;   // 0x54
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::Message > field_58_;   // 0x58
};

// 0x00000001410F4750
void Message_1410F4C10::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // optional fixed32 field_18 = 2;
  if (has_field_18()) {
    ::google::protobuf::internal::WireFormatLite::WriteFixed32(
      2, this->field_18(), output);
  }

  // optional fixed32 field_1c = 3;
  if (has_field_1c()) {
    ::google::protobuf::internal::WireFormatLite::WriteFixed32(
      3, this->field_1c(), output);
  }

  // optional fixed32 field_50 = 4;
  if (has_field_50()) {
    ::google::protobuf::internal::WireFormatLite::WriteFixed32(
      4, this->field_50(), output);
  }

  // repeated message field_20 = 7;
  for (int i = 0; i < this->field_20_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      7, this->field_20(i), output);
  }

  // repeated message field_38 = 9;
  for (int i = 0; i < this->field_38_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      9, this->field_38(i), output);
  }

  // repeated message field_58 = 11;
  for (int i = 0; i < this->field_58_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      11, this->field_58(i), output);
  }

  // optional fixed32 field_54 = 12;
  if (has_field_54()) {
    ::google::protobuf::internal::Inline_WriteFixed32(
      12, this->field_54(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
}
