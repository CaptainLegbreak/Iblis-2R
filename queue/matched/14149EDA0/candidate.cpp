// A protobuf 2.6 lite message's SerializeWithCachedSizes as protoc 2.6.1 writes it (drafted from the tags, the has-bits
// and the writers of the original); a lite message keeps its unknown fields as a string.
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message_lite.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_lite_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

// wire_format_lite.cc's, inlined by link-time code generation
__forceinline void WireFormatLite::WriteMessage(int field_number,
                                                const MessageLite& value,
                                                io::CodedOutputStream* output) {
  WriteTag(field_number, WIRETYPE_LENGTH_DELIMITED, output);
  const int size = value.GetCachedSize();
  output->WriteVarint32(size);
  value.SerializeWithCachedSizes(output);
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_14149EDA0 : public ::google::protobuf::MessageLite
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::MessageLite& field1() const { return field1_ != NULL ? *field1_ : *default_instance_->field1_; }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::string& field2() const { return *field2_; }
    inline bool has_field3() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const ::google::protobuf::string& field3() const { return *field3_; }
    inline bool has_field4() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline const ::google::protobuf::string& field4() const { return *field4_; }
    inline bool has_field10() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline const ::google::protobuf::MessageLite& field10() const { return field10_ != NULL ? *field10_ : *default_instance_->field10_; }
    inline const ::google::protobuf::string& unknown_fields() const { return _unknown_fields_; }
    static Message_14149EDA0* default_instance_;   // 0x0000000141D221C8
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::string _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::MessageLite* field1_;   // 0x38
    ::google::protobuf::string* field2_;   // 0x40
    ::google::protobuf::string* field3_;   // 0x48
    ::google::protobuf::string* field4_;   // 0x50
    ::google::protobuf::MessageLite* field10_;   // 0x58
};

// 0x000000014149EDA0
void Message_14149EDA0::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // optional Message field1 = 1;
  if (has_field1()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessage(
      1, this->field1(), output);
  }

  // optional StringMaybeAliased field2 = 2;
  if (has_field2()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      2, this->field2(), output);
  }

  // optional StringMaybeAliased field3 = 3;
  if (has_field3()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      3, this->field3(), output);
  }

  // optional BytesMaybeAliased field4 = 4;
  if (has_field4()) {
    ::google::protobuf::internal::WireFormatLite::WriteBytesMaybeAliased(
      4, this->field4(), output);
  }

  // optional Message field10 = 10;
  if (has_field10()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessage(
      10, this->field10(), output);
  }

  output->WriteRaw(unknown_fields().data(),
                   static_cast<int>(unknown_fields().size()));
}
