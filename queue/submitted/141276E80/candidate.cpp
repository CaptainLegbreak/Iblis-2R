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

class Message_141277280 : public ::google::protobuf::Message
{
public:
    inline int field_18_size() const { return field_18_.size(); }
    inline ::google::protobuf::uint32 field_18(int index) const { return field_18_.Get(index); }
    inline int field_30_size() const { return field_30_.size(); }
    inline const ::google::protobuf::Message& field_30(int index) const { return field_30_.Get(index); }
    inline int field_48_size() const { return field_48_.size(); }
    inline const ::google::protobuf::Message& field_48(int index) const { return field_48_.Get(index); }
    inline int field_60_size() const { return field_60_.size(); }
    inline const ::google::protobuf::Message& field_60(int index) const { return field_60_.Get(index); }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::RepeatedField< ::google::protobuf::uint32 > field_18_;   // 0x18
    mutable int _field_18_cached_byte_size_;   // 0x28
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::Message > field_30_;   // 0x30
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::Message > field_48_;   // 0x48
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::Message > field_60_;   // 0x60
};

// 0x0000000141276E80
void Message_141277280::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // repeated fixed32 field_18 = 1 [packed = true];
  if (this->field_18_size() > 0) {
    ::google::protobuf::internal::WireFormatLite::WriteTag(1, ::google::protobuf::internal::WireFormatLite::WIRETYPE_LENGTH_DELIMITED, output);
    output->WriteVarint32(_field_18_cached_byte_size_);
  }
  for (int i = 0; i < this->field_18_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteFixed32NoTag(
      this->field_18(i), output);
  }

  // repeated message field_30 = 2;
  for (int i = 0; i < this->field_30_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      2, this->field_30(i), output);
  }

  // repeated message field_48 = 3;
  for (int i = 0; i < this->field_48_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      3, this->field_48(i), output);
  }

  // repeated message field_60 = 4;
  for (int i = 0; i < this->field_60_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      4, this->field_60(i), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
}
