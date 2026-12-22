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

class Object_1411A3250 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::string& field_18() const { return *field_18_; }
    inline int field_20_size() const { return field_20_.size(); }
    inline const ::google::protobuf::Message& field_20(int index) const { return field_20_.Get(index); }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field_18_;   // 0x18
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::Message > field_20_;   // 0x20
};

// 0x00000001411A3650
void Object_1411A3250::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // optional string field_18 = 4;
  if (has_field_18()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      4, this->field_18(), output);
  }

  // repeated message field_20 = 5;
  for (int i = 0; i < this->field_20_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      5, this->field_20(i), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
}
