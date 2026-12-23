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


// non-original: these stand in for inlined checks and loops that the compiler proves away; only their effect on the layout stays.
static __forceinline int VanishingLoop(int n) { int r = 0; for (int i = 0; i < n; ++i) r += i; return r; }
static __forceinline void VanishingCheck(bool bOk) { if (!bOk) *reinterpret_cast<volatile char*>(3) = 0; }
class Message_1412B3B10 : public ::google::protobuf::Message
{
public:
    __forceinline bool has_field_4c() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    __forceinline ::google::protobuf::uint32 field_4c() const { return field_4c_; }
    __forceinline bool has_field_18() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    __forceinline const ::google::protobuf::string& field_18() const { return *field_18_; }
    __forceinline int field_20_size() const { return field_20_.size(); }
    __forceinline const ::google::protobuf::string& field_20(int index) const { return field_20_.Get(index); }
    __forceinline int field_38_size() const { return field_38_.size(); }
    __forceinline ::google::protobuf::uint32 field_38(int index) const { return field_38_.Get(index); }
    __forceinline bool has_field_50() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    __forceinline bool field_50() const { return field_50_; }
    __forceinline bool has_field_51() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    __forceinline bool field_51() const { return field_51_; }
    __forceinline bool has_field_84() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    __forceinline ::google::protobuf::uint32 field_84() const { return field_84_; }
    __forceinline int field_58_size() const { return field_58_.size(); }
    __forceinline ::google::protobuf::uint32 field_58(int index) const { return field_58_.Get(index); }
    __forceinline int field_70_size() const { return field_70_.size(); }
    __forceinline ::google::protobuf::uint32 field_70(int index) const { return field_70_.Get(index); }
    __forceinline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field_18_;   // 0x18
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::string > field_20_;   // 0x20
    ::google::protobuf::RepeatedField< ::google::protobuf::uint32 > field_38_;   // 0x38
    mutable int _field_38_cached_byte_size_;   // 0x48
    ::google::protobuf::uint32 field_4c_;   // 0x4C
    bool field_50_;   // 0x50
    bool field_51_;   // 0x51
    ::google::protobuf::RepeatedField< ::google::protobuf::uint32 > field_58_;   // 0x58
    mutable int _field_58_cached_byte_size_;   // 0x68
    ::google::protobuf::RepeatedField< ::google::protobuf::uint32 > field_70_;   // 0x70
    mutable int _field_70_cached_byte_size_;   // 0x80
    ::google::protobuf::uint32 field_84_;   // 0x84
};

// 0x00000001412B3B10
void Message_1412B3B10::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
    VanishingLoop(1);
  // optional uint32 field_4c = 1;
  if (has_field_4c()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      1, this->field_4c(), output);
  }

  // optional string field_18 = 2;
  if (has_field_18()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      2, this->field_18(), output);
    for (int nOnce = 1; nOnce; --nOnce) {}
  }

  // repeated string field_20 = 3;
  for (int i = 0; i < this->field_20_size(); ++i) {
    VanishingLoop(2);
    VanishingCheck(VanishingLoop(0) == 0);
    ::google::protobuf::internal::WireFormatLite::WriteString(
      3, this->field_20(i), output);
    VanishingCheck(VanishingLoop(0) == 0);
    VanishingCheck(VanishingLoop(1) == 0);
  }

  // repeated uint32 field_38 = 4 [packed = true];
  if (this->field_38_size() > 0) {
    VanishingLoop(2);
    ::google::protobuf::internal::WireFormatLite::WriteTag(4, ::google::protobuf::internal::WireFormatLite::WIRETYPE_LENGTH_DELIMITED, output);
    output->WriteVarint32(_field_38_cached_byte_size_);
  }
  for (int i = 0; i < this->field_38_size(); ++i) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32NoTag(
      this->field_38(i), output);
  }

  // optional bool field_50 = 5;
  if (has_field_50()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      5, this->field_50(), output);
  }

  // optional bool field_51 = 6;
  if (has_field_51()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      6, this->field_51(), output);
  }

  // optional uint32 field_84 = 7;
  if (has_field_84()) {
    VanishingCheck(VanishingLoop(1) == 0);
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      7, this->field_84(), output);
  }

  // repeated uint32 field_58 = 9 [packed = true];
  if (this->field_58_size() > 0) {
    ::google::protobuf::internal::WireFormatLite::WriteTag(9, ::google::protobuf::internal::WireFormatLite::WIRETYPE_LENGTH_DELIMITED, output);
    output->WriteVarint32(_field_58_cached_byte_size_);
  }
  for (int i = 0; i < this->field_58_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32NoTag(
      this->field_58(i), output);
  }

  // repeated uint32 field_70 = 10 [packed = true];
  if (this->field_70_size() > 0) {
    ::google::protobuf::internal::WireFormatLite::WriteTag(10, ::google::protobuf::internal::WireFormatLite::WIRETYPE_LENGTH_DELIMITED, output);
    output->WriteVarint32(_field_70_cached_byte_size_);
  }
  for (int i = 0; i < this->field_70_size(); ++i) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32NoTag(
      this->field_70(i), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
}
