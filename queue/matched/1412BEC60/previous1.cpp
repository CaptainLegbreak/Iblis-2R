// SerializeWithCachedSizes of a protobuf 2.6 generated message with three optional bool fields, as protoc 2.6.1 writes it.
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/io/coded_stream_ltcg.h"
#include "google/protobuf/wire_format.h"
#include "google/protobuf/wire_format_ltcg.h"
#include "google/protobuf/wire_format_lite_ltcg.h"

class Message_1412BEC60 : public ::google::protobuf::Message
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline bool field1() const { return field1_; }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline bool field2() const { return field2_; }
    inline bool has_field3() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline bool field3() const { return field3_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    bool field1_;   // 0x18
    bool field2_;   // 0x19
    bool field3_;   // 0x1A
};

// 0x00000001412BEC60
void Message_1412BEC60::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // optional bool field1 = 1;
  if (has_field1()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(1, this->field1(), output);
  }

  // optional bool field2 = 2;
  if (has_field2()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(2, this->field2(), output);
  }

  // optional bool field3 = 3;
  if (has_field3()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(3, this->field3(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
}
