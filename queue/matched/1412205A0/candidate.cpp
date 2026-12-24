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


class Message_14121A450 : public ::google::protobuf::Message
{
};


struct ExtensionSet_141221170
{
    char aData[0x28];
};
// ExtensionSet::SerializeWithCachedSizes: writes the extensions whose field numbers fall in [nStart, nEnd)
void sub_0000000140A32C30(ExtensionSet_141221170* pSet, int nStart, int nEnd, void* pOutput);   // 0x0000000140A32C30

class Message_1412205A0 : public ::google::protobuf::Message
{
public:
    inline bool has_field1() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::uint64 field1() const { return field1_; }
    inline bool has_field2() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const Message_14121A450& field2() const { return field2_ != NULL ? *field2_ : *default_instance_->field2_; }
    inline bool has_field3() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const Message_14121A450& field3() const { return field3_ != NULL ? *field3_ : *default_instance_->field3_; }
    inline bool has_field4() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline const ::google::protobuf::string& field4() const { return *field4_; }
    inline bool has_field5() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline const ::google::protobuf::string& field5() const { return *field5_; }
    inline bool has_field6() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline const ::google::protobuf::string& field6() const { return *field6_; }
    inline bool has_field7() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline ::google::protobuf::uint64 field7() const { return field7_; }
    inline bool has_field8() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline ::google::protobuf::uint64 field8() const { return field8_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_1412205A0* default_instance_;   // 0x0000000141D21260
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    mutable ExtensionSet_141221170 _extensions_;   // 0x08
    ::google::protobuf::UnknownFieldSet _unknown_fields_;   // 0x30
    ::google::protobuf::uint32 _has_bits_[1];   // 0x38
    mutable int _cached_size_;   // 0x3C
    ::google::protobuf::uint64 field1_;   // 0x40
    Message_14121A450* field2_;   // 0x48
    Message_14121A450* field3_;   // 0x50
    ::google::protobuf::string* field4_;   // 0x58
    ::google::protobuf::string* field5_;   // 0x60
    ::google::protobuf::string* field6_;   // 0x68
    ::google::protobuf::uint64 field7_;   // 0x70
    ::google::protobuf::uint64 field8_;   // 0x78
};

// 0x00000001412205A0
void Message_1412205A0::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // optional field 1
  if (has_field1()) {
    ::google::protobuf::internal::WireFormatLite::WriteFixed64(1, this->field1(), output);
  }

  // optional field 2
  if (has_field2()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(2, this->field2(), output);
  }

  // optional field 3
  if (has_field3()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(3, this->field3(), output);
  }

  // optional field 4
  if (has_field4()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(4, this->field4(), output);
  }

  // optional field 5
  if (has_field5()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(5, this->field5(), output);
  }

  // optional field 6
  if (has_field6()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(6, this->field6(), output);
  }

  // optional field 7
  if (has_field7()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(7, this->field7(), output);
  }

  // optional field 8
  if (has_field8()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(8, this->field8(), output);
  }

  // Extension range [100, 10000)
  sub_0000000140A32C30(&_extensions_, 100, 10000, output);

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
}
