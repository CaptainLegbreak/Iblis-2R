// A protobuf 2.6 generated message's SerializeWithCachedSizes as protoc 2.6.1 writes it, for a message with an
// extension range.
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_lite_ltcg.h"
#include "google/protobuf/wire_format.h"

class Message_141115360 : public ::google::protobuf::Message
{
};


struct ExtensionSet_141221170
{
    char aData[0x28];
};
// ExtensionSet::SerializeWithCachedSizes: writes the extensions whose field numbers fall in [nStart, nEnd)
void sub_0000000140A32C30(ExtensionSet_141221170* pSet, int nStart, int nEnd, void* pOutput);   // 0x0000000140A32C30

class Message_1412207D0 : public ::google::protobuf::Message
{
};

class Message_141217240 : public ::google::protobuf::Message
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::uint32 field1() const { return field1_; }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint32 field2() const { return field2_; }
    inline int field3_size() const { return field3_.size(); }
    inline const Message_141115360& field3(int index) const { return field3_.Get(index); }
    inline int field4_size() const { return field4_.size(); }
    inline const Message_1412207D0& field4(int index) const { return field4_.Get(index); }
    inline bool has_field6() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline ::google::protobuf::uint32 field6() const { return field6_; }
    inline bool has_field7() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline ::google::protobuf::int32 field7() const { return field7_; }
    inline bool has_field8() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline const ::google::protobuf::string& field8() const { return *field8_; }
    inline bool has_field10() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline const ::google::protobuf::string& field10() const { return *field10_; }
    inline bool has_field11() const { return (_has_bits_[0] & 0x00000100u) != 0; }
    inline ::google::protobuf::uint32 field11() const { return field11_; }
    inline bool has_field13() const { return (_has_bits_[0] & 0x00000200u) != 0; }
    inline bool field13() const { return field13_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    mutable ExtensionSet_141221170 _extensions_;   // 0x08
    ::google::protobuf::UnknownFieldSet _unknown_fields_;   // 0x30
    ::google::protobuf::uint32 _has_bits_[1];   // 0x38
    mutable int _cached_size_;   // 0x3C
    ::google::protobuf::uint32 field1_;   // 0x40
    ::google::protobuf::uint32 field2_;   // 0x44
    ::google::protobuf::RepeatedPtrField< Message_141115360 > field3_;   // 0x48
    ::google::protobuf::RepeatedPtrField< Message_1412207D0 > field4_;   // 0x60
    ::google::protobuf::uint32 field6_;   // 0x78
    ::google::protobuf::int32 field7_;   // 0x7C
    ::google::protobuf::string* field8_;   // 0x80
    ::google::protobuf::string* field10_;   // 0x88
    ::google::protobuf::uint32 field11_;   // 0x90
    bool field13_;   // 0x94
};

// 0x0000000141217240
void Message_141217240::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // optional field 1
  if (has_field1()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(1, this->field1(), output);
  }

  // optional field 2
  if (has_field2()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(2, this->field2(), output);
  }

  // repeated field 3
  for (int i = 0; i < this->field3_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(3, this->field3(i), output);
  }

  // repeated field 4
  for (int i = 0; i < this->field4_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(4, this->field4(i), output);
  }

  // optional field 6
  if (has_field6()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(6, this->field6(), output);
  }

  // optional field 7
  if (has_field7()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(7, this->field7(), output);
  }

  // optional field 8
  if (has_field8()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(8, this->field8(), output);
  }

  // optional field 10
  if (has_field10()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(10, this->field10(), output);
  }

  // optional field 11
  if (has_field11()) {
    ::google::protobuf::internal::Inline_WriteFixed32(11, this->field11(), output);
  }

  // optional field 13
  if (has_field13()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(13, this->field13(), output);
  }

  // Extension range [100, 10000)
  sub_0000000140A32C30(&_extensions_, 100, 10000, output);

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
}
