// iblis: std:c++17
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

class Message_1412B4BE0 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::string& field_18() const { return *field_18_; }
    inline int field_20_size() const { return field_20_.size(); }
    inline ::google::protobuf::uint32 field_20(int index) const { return field_20_.Get(index); }
    inline bool has_field_34() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline bool field_34() const { return field_34_; }
    inline bool has_field_35() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline bool field_35() const { return field_35_; }
    inline bool has_field_38() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline ::google::protobuf::uint32 field_38() const { return field_38_; }
    inline int field_40_size() const { return field_40_.size(); }
    inline ::google::protobuf::uint32 field_40(int index) const { return field_40_.Get(index); }
    inline int field_58_size() const { return field_58_.size(); }
    inline ::google::protobuf::uint32 field_58(int index) const { return field_58_.Get(index); }
    inline int field_70_size() const { return field_70_.size(); }
    inline ::google::protobuf::uint32 field_70(int index) const { return field_70_.Get(index); }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field_18_;   // 0x18
    ::google::protobuf::RepeatedField< ::google::protobuf::uint32 > field_20_;   // 0x20
    mutable int _field_20_cached_byte_size_;   // 0x30
    bool field_34_;   // 0x34
    bool field_35_;   // 0x35
    ::google::protobuf::uint32 field_38_;   // 0x38
    ::google::protobuf::RepeatedField< ::google::protobuf::uint32 > field_40_;   // 0x40
    mutable int _field_40_cached_byte_size_;   // 0x50
    ::google::protobuf::RepeatedField< ::google::protobuf::uint32 > field_58_;   // 0x58
    mutable int _field_58_cached_byte_size_;   // 0x68
    ::google::protobuf::RepeatedField< ::google::protobuf::uint32 > field_70_;   // 0x70
    mutable int _field_70_cached_byte_size_;   // 0x80
};

// 0x00000001412B4BE0
void Message_1412B4BE0::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const { ::google::protobuf::io::CodedOutputStream*& l_output = output;
  // optional string field_18 = 2;
  if (has_field_18()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      2, this->field_18(), l_output);
  }

  // repeated uint32 field_20 = 4 [packed = true];
  if (this->field_20_size() > 0) {
    ::google::protobuf::internal::WireFormatLite::WriteTag(4, ::google::protobuf::internal::WireFormatLite::WIRETYPE_LENGTH_DELIMITED, output);
    output->WriteVarint32(_field_20_cached_byte_size_);
  }
  for (int i = 0; i < this->field_20_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32NoTag(
      this->field_20(i), l_output);
  }

  // optional bool field_34 = 5;
  if (has_field_34()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      5, this->field_34(), output);
  }

  // optional bool field_35 = 6;
  if (has_field_35()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      6, this->field_35(), l_output);
  }

  // optional uint32 field_38 = 7;
  if (has_field_38()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      7, this->field_38(), l_output);
  }

  // repeated uint32 field_40 = 9 [packed = true];
  if (this->field_40_size() > 0) {
    ::google::protobuf::internal::WireFormatLite::WriteTag(9, ::google::protobuf::internal::WireFormatLite::WIRETYPE_LENGTH_DELIMITED, l_output);
    l_output->WriteVarint32(_field_40_cached_byte_size_);
  }
  for (int i = 0; i < this->field_40_size(); i++) {
            // non-original: a loop that vanishes; it only changes how the optimizer orders what is around it
            for (int nOnce = 1; nOnce; --nOnce) {}
    ::google::protobuf::internal::WireFormatLite::WriteUInt32NoTag(
      this->field_40(i), l_output);
  }

  // repeated uint32 field_58 = 10 [packed = true];
  if (this->field_58_size() > 0) {
    ::google::protobuf::internal::WireFormatLite::WriteTag(10, ::google::protobuf::internal::WireFormatLite::WIRETYPE_LENGTH_DELIMITED, l_output);
    l_output->WriteVarint32(_field_58_cached_byte_size_);
  }
  for (int i = 0; i < this->field_58_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32NoTag(
      this->field_58(i), output);
  }

  // repeated uint32 field_70 = 11 [packed = true];
  if (this->field_70_size() > 0) {
    ::google::protobuf::internal::WireFormatLite::WriteTag(11, ::google::protobuf::internal::WireFormatLite::WIRETYPE_LENGTH_DELIMITED, l_output);
    l_output->WriteVarint32(_field_70_cached_byte_size_);
  }
  for (int i = 0; i < this->field_70_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32NoTag(
      this->field_70(i), l_output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
}
