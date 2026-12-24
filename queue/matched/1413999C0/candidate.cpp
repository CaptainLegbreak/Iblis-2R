// A protobuf 2.6.1 lite message's SerializeWithCachedSizes, as protoc writes it (unknown fields kept as a string):
// three optional strings, an optional uint32 and a repeated string.
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message_lite.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/io/coded_stream_ltcg.h"
#include "google/protobuf/wire_format_ltcg.h"


class Object_1413999C0 : public ::google::protobuf::MessageLite
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::string& field1() const { return *field1_; }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::string& field2() const { return *field2_; }
    inline bool has_field3() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const ::google::protobuf::string& field3() const { return *field3_; }
    inline bool has_field4() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline ::google::protobuf::uint32 field4() const { return field4_; }
    inline int field5_size() const { return field5_.size(); }
    inline const ::google::protobuf::string& field5(int index) const { return field5_.Get(index); }
    inline const ::google::protobuf::string& unknown_fields() const { return _unknown_fields_; }
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::string _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field1_;   // 0x38
    ::google::protobuf::string* field2_;   // 0x40
    ::google::protobuf::string* field3_;   // 0x48
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::string> field5_;   // 0x50
    ::google::protobuf::uint32 field4_;   // 0x68
};

// 0x00000001413999C0
void Object_1413999C0::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // optional string field1 = 1;
  if (has_field1()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      1, this->field1(), output);
  }

  // optional string field2 = 2;
  if (has_field2()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      2, this->field2(), output);
  }

  // optional string field3 = 3;
  if (has_field3()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      3, this->field3(), output);
  }

  // optional uint32 field4 = 4;
  if (has_field4()) {
    // WireFormatLite::WriteUInt32, inlined: the tag, then the value
    ::google::protobuf::uint32 value = this->field4();
    output->WriteVarint32(::google::protobuf::internal::WireFormatLite::MakeTag(
        4, ::google::protobuf::internal::WireFormatLite::WIRETYPE_VARINT));
    output->WriteVarint32(value);
  }

  // repeated string field5 = 5;
  for (int i = 0; i < this->field5_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteString(
      5, this->field5(i), output);
  }

  output->WriteRaw(unknown_fields().data(),
                   unknown_fields().size());
}
